# VOI 09 Bài 3 - Đường lên Bái Đính

Đề bài: [https://oj.vnoi.info/problem/pagoda](https://oj.vnoi.info/problem/pagoda) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Đặt M = max(A, B) và V = số đảo của min(đảo A, đảo B). Cần hoán vị X của các chữ số của C sao cho X > M (so từ trái) và X nhỏ hơn V khi so từ phải sang; X nhỏ nhất.

X nhỏ nhất thì phần chung đầu tiên với M phải dài nhất: thử i từ n−1 về 0, đặt X[0..i−1] = M[0..i−1] và chữ số d > M[i] nhỏ nhất sao cho phần còn lại (tập chữ số R, vị trí i+1..n−1) xếp được thỏa điều kiện từ phải. Kiểm tra nhanh: (a) tồn tại vị trí j và chữ số e < V[j] với V[j+1..] cộng e nằm trong R — với mỗi e chỉ cần xét j lớn nhất có V[j] > e; hoặc (b) R đúng bằng V[i+1..] và phần đã đặt nhỏ hơn V khi so từ phải.

Khi đã chọn (i, d), dựng khối nhỏ nhất: ứng viên ứng với mỗi j là [các chữ số còn lại xếp tăng] + e (lớn nhất có thể < V[j]) + V[j+1..]. So sánh các ứng viên theo từng mảnh (dãy cùng chữ số, đoạn của V) dùng băm để tìm tiền tố chung.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau hoan vi(800+600 co dap an)+n=2e5
- Ghi chú: thu tien to dai nhat + dung khoi bang so sanh manh/bam

## File

- `PAGODA.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2009/Bai3_pagoda 300
```
