#!/usr/bin/env bash
# Locate the real sky130_fd_sc_hd liberty. Prints the path, or nothing if not found.
# Override: export SKY130_LIB=/path/to/sky130_fd_sc_hd__tt_025C_1v80.lib
LIBN=sky130_fd_sc_hd__tt_025C_1v80.lib
if [ -n "$SKY130_LIB" ] && [ -f "$SKY130_LIB" ]; then echo "$SKY130_LIB"; exit 0; fi
for root in "$PDK_ROOT" "$HOME/.ciel" "$HOME/.volare" "/usr/local/share/pdk" "/opt/pdk"; do
  [ -z "$root" ] && continue
  f=$(find -L "$root" -name "$LIBN" -path "*sky130A*" 2>/dev/null | head -1)
  [ -n "$f" ] && { echo "$f"; exit 0; }
done
f=$(find /nix/store -maxdepth 6 -name "$LIBN" 2>/dev/null | head -1)
[ -n "$f" ] && echo "$f"
exit 0
