#!/bin/bash

SESSION="kv260"
PORTS=(/dev/ttyUSB*)

tmux new-session -d -s "$SESSION" \
    "picocom -b 115200 ${PORTS[0]}"

for port in "${PORTS[@]:1}"; do
    tmux split-window -t "$SESSION" \
        "picocom -b 115200 $port"
    tmux select-layout -t "$SESSION" tiled
done

tmux set-option -t "$SESSION" pane-border-status top
tmux attach-session -t "$SESSION"
