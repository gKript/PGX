# Riferimento di pgx_ctrl (PicGIMX): stessa aritmetica intera del C, operazione per operazione.
# PowerShell 5.1, nessuna dipendenza. Tutto in [long] (64 bit): il C usa int32 con somme SATURATE,
# quindi qui la saturazione a 32 bit e' esplicita.
#
# Uso:   powershell -NoProfile -ExecutionPolicy Bypass -File pgx_ctrl_ref.ps1
#        (esegue i controlli interni e riscrive pgx_ctrl_test_vectors.h accanto a questo file)
#
# Regole (devono coincidere con src/pgx_ctrl.c):
#   - le somme a 32 bit SATURANO, non vanno mai in overflow;
#   - shift destro aritmetico (floor) anche sui negativi;
#   - arrotondamento: acc = acc + 2^(shift-1), poi acc >> shift (nessun arrotondamento se shift = 0);
#   - un prodotto int16 x int16 sta sempre in int32: |a*b| <= 32768*32768 = 2^30.

$ErrorActionPreference = 'Stop'
$I32_MAX = [long]2147483647
$I32_MIN = [long]-2147483648
$I16_MAX = [long]32767
$I16_MIN = [long]-32768

function SatAdd([long]$a, [long]$b) {
    $s = $a + $b
    if ($s -gt $I32_MAX) { return $I32_MAX }
    if ($s -lt $I32_MIN) { return $I32_MIN }
    return $s
}
function Clamp([long]$v, [long]$lo, [long]$hi) {
    if ($v -lt $lo) { return $lo }
    if ($v -gt $hi) { return $hi }
    return $v
}
function CheckI16([long]$v, [string]$what) {
    if ($v -lt $I16_MIN -or $v -gt $I16_MAX) { throw "$what fuori da int16: $v" }
    return $v
}
function RShiftRound([long]$acc, [int]$shift) {
    if ($shift -gt 0) { $acc = SatAdd $acc ([long]1 -shl ($shift - 1)) }
    return [long]($acc -shr $shift)
}
function FloorDiv([long]$a, [long]$b) { return [long][math]::Floor([double]$a / [double]$b) }

# ------------------------------------------------------------------ nucleo matrice x vettore
# u[o] = clamp( round( (B[o] + sum_i K[o*nIn+i]*x[i]) / 2^shift ) , lo , hi )   ($B = $null: nessun bias)
function MatVec([int]$nIn, [int]$nOut, [long[]]$K, $B, [int]$shift, [long]$lo, [long]$hi, [long[]]$x) {
    if ($K.Length -ne $nIn * $nOut -or $x.Length -ne $nIn) { throw "dimensioni" }
    if ($shift -lt 0 -or $shift -gt 15 -or $lo -gt $hi) { throw "parametri" }
    $u = New-Object 'long[]' $nOut
    for ($o = 0; $o -lt $nOut; $o++) {
        $acc = [long]0
        if ($null -ne $B) { $acc = [long]$B[$o] }
        for ($i = 0; $i -lt $nIn; $i++) {
            $acc = SatAdd $acc ((CheckI16 $K[$o * $nIn + $i] 'K') * (CheckI16 $x[$i] 'x'))
        }
        $acc = RShiftRound $acc $shift
        $u[$o] = Clamp $acc $lo $hi
    }
    return , $u
}

# ------------------------------------------------------------------ PID
# Ki e Kd includono il periodo di campionamento. Derivata sulla misura. Anti-windup: integrale
# limitato all'intervallo d'uscita (scala <<shift).
function NewPid([long]$kp, [long]$ki, [long]$kd, [int]$shift, [long]$omin, [long]$omax) {
    if ($shift -lt 0 -or $shift -gt 15 -or $omin -gt $omax) { throw "parametri pid" }
    foreach ($v in @($kp, $ki, $kd, $omin, $omax)) { [void](CheckI16 $v 'parametro') }
    return @{ kp = $kp; ki = $ki; kd = $kd; shift = $shift; omin = $omin; omax = $omax; integ = [long]0; prev = [long]0; primed = $false }
}
function PidStep($p, [long]$sp, [long]$pv) {
    [void](CheckI16 $sp 'sp'); [void](CheckI16 $pv 'pv')
    $e = $sp - $pv                                   # |e| <= 65535
    $pt = $p.kp * $e                                 # |.| <= 32768*65535 < 2^31
    $p.integ = SatAdd $p.integ ($p.ki * $e)
    $p.integ = Clamp $p.integ ($p.omin -shl $p.shift) ($p.omax -shl $p.shift)
    $d = [long]0
    if ($p.primed) { $d = $p.prev - $pv }
    $dt = $p.kd * $d
    $acc = SatAdd (SatAdd $pt $p.integ) $dt
    $out = Clamp (RShiftRound $acc $p.shift) $p.omin $p.omax
    $p.prev = $pv
    $p.primed = $true
    return $out
}

# ------------------------------------------------------------------ scenari
function ScenarioPidPlant {
    # anello chiuso con un impianto termico fittizio (pv in 0,01 gradi, uscita 0..255); il C riesegue
    # la sequenza registrata in anello aperto
    $p = NewPid 20 2 40 6 0 255
    $amb = [long]2000; $pv = [long]2000
    $sps = @(); $pvs = @(); $outs = @()
    for ($t = 0; $t -lt 48; $t++) {
        $sp = if ($t -lt 24) { 3700 } else { 3000 }
        $meas = $pv + $(if ($t -eq 36) { 900 } else { 0 })   # un picco del sensore
        $out = PidStep $p $sp $meas
        $sps += $sp; $pvs += $meas; $outs += $out
        $pv = $pv + (FloorDiv ($out * 3 - (FloorDiv ($pv - $amb) 10)) 4)
        $pv = Clamp $pv 0 8000
    }
    return @{ kp = 20; ki = 2; kd = 40; shift = 6; omin = 0; omax = 255; sp = $sps; pv = $pvs; out = $outs }
}
function ScenarioPidExtreme {
    # valori al limite di int16: saturazione e assenza di overflow
    $p = NewPid 32767 32767 32767 15 -32767 32767
    $seq = @( @(32767, -32768), @(32767, -32768), @(-32768, 32767), @(-32768, 32767), @(0, 0), @(100, 32767), @(-100, -32768) )
    $sps = @(); $pvs = @(); $outs = @()
    foreach ($s in $seq) { $sps += $s[0]; $pvs += $s[1]; $outs += (PidStep $p $s[0] $s[1]) }
    return @{ kp = 32767; ki = 32767; kd = 32767; shift = 15; omin = -32767; omax = 32767; sp = $sps; pv = $pvs; out = $outs }
}
function ScenarioMvBasic {
    $K = [long[]]@(100, -50, 25, -7, 90, 3); $B = [long[]]@(1000, -2000)
    $xs = @( @(0, 0, 0), @(100, 200, -300), @(-1000, 500, 250), @(32767, 32767, 32767), @(-32768, -32768, -32768), @(1, -1, 1), @(300, 300, 300), @(-300, 0, 300) )
    $us = @(); foreach ($x in $xs) { $us += , (MatVec 3 2 $K $B 8 -127 127 ([long[]]$x)) }
    return @{ nIn = 3; nOut = 2; K = $K; B = $B; shift = 8; lo = -127; hi = 127; xs = $xs; us = $us }
}
function ScenarioMvExtreme {
    $K = [long[]]@(32767, 32767, 32767, 32767)
    $xs = @( @(32767, 32767, 32767, 32767), @(-32768, -32768, -32768, -32768), @(32767, -32768, 32767, -32768), @(1, 2, 3, 4) )
    $us = @(); foreach ($x in $xs) { $us += , (MatVec 4 1 $K $null 0 -32768 32767 ([long[]]$x)) }
    return @{ nIn = 4; nOut = 1; K = $K; B = $null; shift = 0; lo = -32768; hi = 32767; xs = $xs; us = $us }
}

# ------------------------------------------------------------------ controlli interni
function Assert($cond, [string]$msg) { if (-not $cond) { throw "CONTROLLO FALLITO: $msg" } }
function SelfChecks($pidCases, $mvCases) {
    foreach ($c in $pidCases) { foreach ($o in $c.out) { Assert ($o -ge $c.omin -and $o -le $c.omax) "uscita PID fuori range" } }
    Assert ($pidCases[0].out[0] -gt 0) "il PID deve partire spingendo"
    Assert ($pidCases[1].out[0] -eq 32767) "caso estremo: la prima uscita deve saturare"
    # a mano: ingresso 0 -> uscita = bias arrotondato
    Assert ($mvCases[0].us[0][0] -eq [long][math]::Floor((1000 + 128) / 256)) "bias 0"
    Assert ($mvCases[0].us[0][1] -eq [long][math]::Floor((-2000 + 128) / 256)) "bias 1"
    # 4 * 32767 * 32767 supera int32: deve saturare, non andare a capo
    Assert ($mvCases[1].us[0][0] -eq 32767) "saturazione positiva"
    Assert ($mvCases[1].us[1][0] -eq -32768) "saturazione negativa"
    # somma mista a mano: 32767*(32767-32768+32767-32768) = -65534, limitata a -32768
    Assert ($mvCases[1].us[2][0] -eq -32768) "somma mista"
    Assert ($mvCases[1].us[3][0] -eq 32767) "somma semplice (327670 limitata)"
}

# ------------------------------------------------------------------ header dei vettori
function Arr([string]$name, [string]$ctype, $values) {
    return "`tstatic const $ctype $name[ $(@($values).Count) ] = { $((@($values) | ForEach-Object { $_ }) -join ', ') };`n"
}
function WriteHeader([string]$path, $pidCases, $mvCases) {
    $s = New-Object System.Text.StringBuilder
    [void]$s.Append("/*`n`tFile name :`tpgim_ctrl_test_vectors.h`n`tProject :`tPicGim`n`n`t\brief`tGENERATED by tests/ctrl/pgx_ctrl_ref.ps1. Do not edit by hand.`n`t\attention`tVettori di test del modulo pgx_ctrl. Il C deve riprodurre le uscite bit per bit.`n*/`n`n")
    [void]$s.Append("#ifndef _PGIMX_CTRL_TEST_VECTORS_H_`n`t#define _PGIMX_CTRL_TEST_VECTORS_H_`n`n")
    [void]$s.Append("`ttypedef struct {`n`t`t_pgx_int16 kp , ki , kd;`n`t`t_pgx_Uint8 shift;`n`t`t_pgx_int16 out_min , out_max;`n`t`t_pgx_Uint8 n;`n`t`tconst _pgx_int16 * sp;`n`t`tconst _pgx_int16 * pv;`n`t`tconst _pgx_int16 * out;`n`t} pgx_ctrl_pid_case;`n`n")
    [void]$s.Append("`ttypedef struct {`n`t`t_pgx_Uint8 n_in , n_out;`n`t`tconst __rom _pgx_int16 * k;`n`t`tconst __rom _pgx_int32 * b;`t//0 = no bias`n`t`t_pgx_Uint8 shift;`n`t`t_pgx_int16 out_min , out_max;`n`t`t_pgx_Uint8 n;`n`t`tconst _pgx_int16 * x;`t//n * n_in, row-major`n`t`tconst _pgx_int16 * u;`t//n * n_out, row-major`n`t} pgx_ctrl_mv_case;`n`n")
    for ($i = 0; $i -lt $pidCases.Count; $i++) {
        [void]$s.Append((Arr "PGX_CTRL_PID${i}_SP" '_pgx_int16' $pidCases[$i].sp))
        [void]$s.Append((Arr "PGX_CTRL_PID${i}_PV" '_pgx_int16' $pidCases[$i].pv))
        [void]$s.Append((Arr "PGX_CTRL_PID${i}_OUT" '_pgx_int16' $pidCases[$i].out))
    }
    [void]$s.Append("`n`t#define PGX_CTRL_NUM_PID_CASES`t$($pidCases.Count)`n`tstatic const pgx_ctrl_pid_case PGX_CTRL_PID_CASES[ PGX_CTRL_NUM_PID_CASES ] = {`n")
    for ($i = 0; $i -lt $pidCases.Count; $i++) {
        $c = $pidCases[$i]; $sep = if ($i -lt $pidCases.Count - 1) { ',' } else { '' }
        [void]$s.Append("`t`t{ $($c.kp), $($c.ki), $($c.kd), $($c.shift), $($c.omin), $($c.omax), $(@($c.sp).Count), PGX_CTRL_PID${i}_SP, PGX_CTRL_PID${i}_PV, PGX_CTRL_PID${i}_OUT }$sep`n")
    }
    [void]$s.Append("`t};`n`n")
    for ($i = 0; $i -lt $mvCases.Count; $i++) {
        $c = $mvCases[$i]
        [void]$s.Append((Arr "PGX_CTRL_MV${i}_K" '_pgx_int16' $c.K))
        if ($null -ne $c.B) { [void]$s.Append((Arr "PGX_CTRL_MV${i}_B" '_pgx_int32' $c.B)) }
        $flatx = @(); foreach ($x in $c.xs) { $flatx += @($x) }
        $flatu = @(); foreach ($u in $c.us) { $flatu += @($u) }
        [void]$s.Append((Arr "PGX_CTRL_MV${i}_X" '_pgx_int16' $flatx))
        [void]$s.Append((Arr "PGX_CTRL_MV${i}_U" '_pgx_int16' $flatu))
    }
    [void]$s.Append("`n`t#define PGX_CTRL_NUM_MV_CASES`t$($mvCases.Count)`n`tstatic const pgx_ctrl_mv_case PGX_CTRL_MV_CASES[ PGX_CTRL_NUM_MV_CASES ] = {`n")
    for ($i = 0; $i -lt $mvCases.Count; $i++) {
        $c = $mvCases[$i]; $sep = if ($i -lt $mvCases.Count - 1) { ',' } else { '' }
        $b = if ($null -ne $c.B) { "PGX_CTRL_MV${i}_B" } else { '0' }
        [void]$s.Append("`t`t{ $($c.nIn), $($c.nOut), PGX_CTRL_MV${i}_K, $b, $($c.shift), $($c.lo), $($c.hi), $(@($c.xs).Count), PGX_CTRL_MV${i}_X, PGX_CTRL_MV${i}_U }$sep`n")
    }
    [void]$s.Append("`t};`n`n#endif`n")
    [IO.File]::WriteAllText($path, $s.ToString(), (New-Object System.Text.UTF8Encoding($false)))
}

$pidCases = @((ScenarioPidPlant), (ScenarioPidExtreme))
$mvCases = @((ScenarioMvBasic), (ScenarioMvExtreme))
SelfChecks $pidCases $mvCases
$out = Join-Path $PSScriptRoot 'pgx_ctrl_test_vectors.h'
WriteHeader $out $pidCases $mvCases
"controlli interni OK"
"PID impianto, sp : " + ($pidCases[0].sp -join ' ')
"PID impianto, pv : " + ($pidCases[0].pv -join ' ')
"PID impianto, out: " + ($pidCases[0].out -join ' ')
"PID estremo, out : " + ($pidCases[1].out -join ' ')
"MV base, uscite  : " + (($mvCases[0].us | ForEach-Object { '[' + ($_ -join ',') + ']' }) -join ' ')
"MV estremo       : " + (($mvCases[1].us | ForEach-Object { '[' + ($_ -join ',') + ']' }) -join ' ')
"scritto $out"
