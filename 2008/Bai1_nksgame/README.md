# VOI 08 Bài 1 - Trò chơi với dãy số

Đề bài: [https://oj.vnoi.info/problem/nksgame](https://oj.vnoi.info/problem/nksgame) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sắp dãy c tăng dần. Với mỗi b_i, giá trị |b_i + c_j| nhỏ nhất đạt tại c_j gần −b_i nhất: chặt nhị phân (lower_bound) tìm vị trí của −b_i rồi xét phần tử đó và phần tử ngay trước. O(n log n).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(500)
- Ghi chú: sap + chat nhi phan

## File

- `NKSGAME.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2008/Bai1_nksgame 300
```
