#!/bin/zsh
# Ghép template của bạn + phần thân (đọc từ stdin) thành file: tools/mk.sh <đường dẫn file .cpp>
mkdir -p ${1:h}; { cat ${0:h}/template_head.cpp; cat; } > $1
