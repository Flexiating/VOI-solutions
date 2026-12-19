# VOI 19 Bài 3 - Số siêu đối xứng

Đề bài: [https://oj.vnoi.info/problem/voi19_aspal](https://oj.vnoi.info/problem/voi19_aspal) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dãy siêu đối xứng độ dài k có dạng S = L + (giữa) + L, với L = X + (tâm) + đảo(X), |X| = ⌊k/4⌋. Vì vậy mỗi chữ số xuất hiện 4·(số lần trong X) + 2·[là tâm] + [là giữa] lần. Một dãy gần siêu đối xứng khi và chỉ khi số dư mod 4 của số lần xuất hiện các chữ số là: k mod 4 = 0: tất cả bằng 0; = 1: đúng một chữ số dư 1; = 2: đúng một chữ số dư 2; = 3: một chữ số dư 3, hoặc một chữ số dư 1 và một chữ số dư 2.

Đếm trong [1, X] bằng quy hoạch động chữ số. Với phần đuôi tự do dài L, số xâu có số lần xuất hiện từng chữ số đồng dư cho trước chỉ phụ thuộc vào "lớp" (bao nhiêu chữ số cần dư 0/1/2/3), 286 lớp; tính trước f[L][lớp] bằng cách đặt từng kí tự. Mỗi tiền tố thử tối đa 100 mẫu đích. Đáp án = đếm(q) − đếm(p) + [p hợp lệ], mod 1e9+7.

Sub 1: duyệt từng số.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau hoan vi(300x2)+lon 50000 chu so
- Ghi chú: du mod 4 + digit DP theo lop

## File

- `ASPAL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2019/Bai3_voi19_aspal 300
```
