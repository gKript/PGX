#!/bin/bash
# Usage: bash census.sh <output folder>. Needs the XC8 path below.
# Census of the PGX modules: each src file compiled alone (and with its dependencies), XC8 v4.00, PIC18F4620.
XC="C:/Users/Danilo/tools/xc8-v4.00/bin/xc8-cc.exe"
DFP="C:/Users/Danilo/tools/dfp/xc8"
R="I:/GitHub Asy/PGX/PicGIMX_Sources/PicGIMX"
I="$R/include"
OUT="$1"; mkdir -p "$OUT"; : > "$OUT/summary.txt"
MODS=$(cat "$(dirname "$0")/mods.txt")
dep() { case "$1" in GCP|SSP) echo SERIAL;; GKH32) echo PRS;; SENSOR) echo AD_CONVERTER;; RTC_DS1302) echo 3WIRE;; LCD_PCD8544|EXTERNAL_MEMORY) echo SPI;; AMG88XX) echo I2C;; esac; }
srcof() { case "$1" in
  CAL_DELAY) echo caldelay;; ERROR) echo error;; EVENTS) echo event;; LCD_HD44780) echo lcd_hd44780;;
  LCD_PCD8544) echo lcd_pcd8544;; FLASH_LVP) echo flash_lvp;; AD_CONVERTER) echo adc;; FONT) echo font;;
  *) echo "$1" | tr 'A-Z' 'a-z';; esac; }
run_one() {  # $1 = label, $2 = list of modules to enable
  local label=$1; shift; local en=" CAL_DELAY $* "
  local defs=()
  for m in $MODS; do
    if [[ "$en" == *" $m "* ]]; then defs+=("-DPGIMX_$m=PGX_ENABLE"); else defs+=("-DPGIMX_$m=PGX_DISABLE"); fi
  done
  local main_src
  local files=()
  for m in "$@"; do
    local s=$(srcof "$m")
    if [ -f "$R/src/pgx_$s.c" ]; then files+=("$R/src/pgx_$s.c");
    elif [ -d "$R/src/pgx_$s" ]; then for f in "$R/src/pgx_$s"/*.c; do files+=("$f"); done;
    else echo "$label: no source for $m" >> "$OUT/summary.txt"; return; fi
  done
  if [ ${#files[@]} -eq 0 ]; then echo "$label: NO FILES" >> "$OUT/summary.txt"; return; fi
  local log="$OUT/$label.log"
  "$XC" -mcpu=18F4620 -mdfp="$DFP" -I"$I" "${defs[@]}" -c "${files[@]}" -o "$OUT/$label.o" > "$log" 2>&1
  local rc=$?
  local errs=$(grep -cE ': (fatal )?error:' "$log")
  local comp=$(grep -c "is compiling" "$log")
  local first=$(grep -E ': (fatal )?error:' "$log" | head -1 | sed 's/.*error: //' | cut -c1-120)
  printf '%-22s exit=%-3s errors=%-3s %s\n' "$label" "$rc" "$errs" "$first" >> "$OUT/summary.txt"
}
for m in $MODS; do
  [ "$m" = "ERROR" ] && continue
  [ "$m" = "CAL_DELAY" ] && continue
  d=$(dep "$m")
  if [ -n "$d" ]; then run_one "$m+$d" "$m" "$d"; else run_one "$m" "$m"; fi
done
run_one "COMBO_SERIAL_SSP_GCP" SERIAL SSP GCP
AIF=("$R/src/pgx_ai_input.c" "$R/src/pgx_ai_net.c")
for f in "${AIF[@]}"; do :; done
"$XC" -mcpu=18F4620 -mdfp="$DFP" -I"$I" -c "$R/src/pgx_ai_input.c" "$R/src/pgx_ai_net.c" -o "$OUT/ai.o" > "$OUT/AI_input_net.log" 2>&1; echo "AI_input_net exit=$? errors=$(grep -cE ": (fatal )?error:" "$OUT/AI_input_net.log")" >> "$OUT/summary.txt"
echo DONE >> "$OUT/summary.txt"
