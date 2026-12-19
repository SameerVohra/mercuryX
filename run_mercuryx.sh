#!/usr/bin/env bash
# MercuryX multi-terminal launcher
#
# Expected executable CLI modes to implement in main.cpp:
#   ./build/mercuryx --server
#   ./build/mercuryx --client TRADER_NAME
#   ./build/mercuryx --monitor
#
# Usage:
#   chmod +x run_mercuryx.sh
#   ./run_mercuryx.sh
#
# Optional:
#   TRADERS=4 ./run_mercuryx.sh
#   BIN=./build/mercuryx SESSION=mercuryx-dev ./run_mercuryx.sh

set -euo pipefail

BIN="${BIN:-./build/mercuryx}"
SESSION="${SESSION:-mercuryx}"
TRADERS="${TRADERS:-2}"

if ! command -v tmux >/dev/null 2>&1; then
    echo "tmux is required. Install it with: sudo apt install tmux"
    exit 1
fi

if [[ ! -x "$BIN" ]]; then
    echo "MercuryX executable not found or not executable: $BIN"
    echo "Build the project first, for example:"
    echo "  cmake -S . -B build && cmake --build build"
    exit 1
fi

if ! [[ "$TRADERS" =~ ^[1-9][0-9]*$ ]]; then
    echo "TRADERS must be a positive integer (got: $TRADERS)"
    exit 1
fi

if tmux has-session -t "$SESSION" 2>/dev/null; then
    echo "tmux session '$SESSION' already exists."
    echo "Attach: tmux attach -t $SESSION"
    echo "Stop:   tmux kill-session -t $SESSION"
    exit 1
fi

# Exchange server and live monitor share the first window.
tmux new-session -d -s "$SESSION" -n exchange
tmux send-keys -t "$SESSION:exchange.0" "$BIN --server" C-m

tmux split-window -h -t "$SESSION:exchange.0"
tmux send-keys -t "$SESSION:exchange.1" "$BIN --monitor" C-m

# Give each trader a separate tmux window.
for ((i = 1; i <= TRADERS; i++)); do
    tmux new-window -t "$SESSION" -n "trader$i"
    tmux send-keys -t "$SESSION:trader$i" "$BIN --client trader$i" C-m
done

tmux select-window -t "$SESSION:exchange"
tmux select-pane -t "$SESSION:exchange.0"

echo "Started MercuryX tmux session: $SESSION"
echo "Attach: tmux attach -t $SESSION"
echo
echo "Controls:"
echo "  Ctrl+B, then n       next window"
echo "  Ctrl+B, then p       previous window"
echo "  Ctrl+B, then arrows  move between panes"
echo "  Ctrl+B, then d       detach (keeps it running)"
echo "  tmux kill-session -t $SESSION   stop all terminals"
echo
tmux attach -t "$SESSION"
