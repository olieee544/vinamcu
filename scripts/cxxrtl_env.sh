# source me: finds the CXXRTL runtime header for any Yosys version.  Sets YOSYS, INCF, H and defines fixinc <generated.cpp>.
# Old Yosys emits #include <backends/cxxrtl/cxxrtl.h>, new Yosys emits <cxxrtl/cxxrtl.h>.  Overrides: YOSYS, CXXRTL_INC, CXXRTL_HDR.
YOSYS=${YOSYS:-yosys}
D=$($YOSYS-config --datdir 2>/dev/null)
INCF=""; for d in "$CXXRTL_INC" "$D/include" "$D/include/backends/cxxrtl/runtime"; do [ -n "$d" ] && [ -d "$d" ] && INCF="$INCF -I$d"; done
H=${CXXRTL_HDR:-$(find ${CXXRTL_INC:-/nonexistent} ${D:-/nonexistent} -name cxxrtl.h 2>/dev/null | head -1)}
fixinc() { if ! grep -q '<cxxrtl/cxxrtl.h>' "$1" && [ -n "$H" ]; then sed -i "s|^#include <[^>]*cxxrtl\.h>|#include \"$H\"|" "$1"; INCF="$INCF -I$(dirname "$H") -I$(dirname "$(dirname "$H")")"; fi; }
