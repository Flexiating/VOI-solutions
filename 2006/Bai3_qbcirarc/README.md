# VOI 06 Bài 3 - Kênh xung yếu

Đề bài: [https://oj.vnoi.info/problem/qbcirarc](https://oj.vnoi.info/problem/qbcirarc) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Kênh xung yếu nằm trên mọi mạch vòng, nên trước hết tìm một mạch vòng C bất kỳ bằng DFS (cạnh quay lui về đỉnh đang trên ngăn xếp). Chỉ các kênh của C (không quá n kênh) có thể xung yếu. Với mỗi kênh e của C, bỏ e rồi kiểm tra đồ thị còn chu trình không bằng DFS ba màu; nếu hết chu trình thì e xung yếu. O(n·(n + m)). Không có kênh nào (kể cả khi mạng không có mạch vòng) thì in −1.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau liet ke chu trinh(600)+n=1000 m=2e4
- Ghi chú: mot chu trinh + thu bo tung canh; -1 khi khong co

## File

- `QBCIRARC.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2006/Bai3_qbcirarc 300
```
