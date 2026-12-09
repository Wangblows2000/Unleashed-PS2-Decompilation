# Sourced by the tests/vmu emulator runners: vmu_slot NAME takes one machine-wide emulator slot exactly like
# tools/run_flycast.sh and tools/input/run_script.py: FIFO queue $L.q/<prio><ns>.<pid> (only the oldest live waiter
# may take a slot; FLYCAST_PRIO=0 sorts first), then a free flock slot $L.<i> of FLYCAST_SLOTS (default 2), held on
# fd 9 until the calling shell exits.
vmu_slot() {
  _L=${XDG_RUNTIME_DIR:-/tmp}/dcport-flycast; _Q=$_L.q; mkdir -p "$_Q"
  _me="${FLYCAST_PRIO:-1}$(date +%s%N).$$"; : > "$_Q/$_me"; _slot=; _told=
  while [ -z "$_slot" ]; do
    _head=
    for _f in $(ls "$_Q" | sort); do
      if kill -0 "${_f##*.}" 2>/dev/null; then _head=$_f; break; fi; rm -f "$_Q/$_f"
    done
    if [ "$_head" = "$_me" ]; then
      for _i in $(seq 0 $(( ${FLYCAST_SLOTS:-2} - 1 ))); do
        exec 9>"$_L.$_i"; if flock -n 9; then _slot=$_i; break; fi; exec 9>&-
      done
    fi
    [ -z "$_slot" ] && { [ -z "$_told" ] && echo "$1: waiting for a free emulator slot" >&2; _told=1; sleep 2; }
  done
  rm -f "$_Q/$_me"
}
