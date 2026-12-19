# VOI 14 Bài 4 - Trò Chơi Với Những Viên Bi

Đề bài: [https://oj.vnoi.info/problem/ballgmvn](https://oj.vnoi.info/problem/ballgmvn) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Với mỗi bi p, tính hướng từ p tới mọi bi khác, chuẩn hóa (chia gcd, đổi dấu để hướng ngược chiều trùng nhau). Các bi cùng hướng thẳng hàng với p. Sắp theo hướng; trong mỗi nhóm có ≥ 2 bi, nếu có bi khác màu p thì ba bi (p, bi đó, một bi khác trong nhóm) không cùng màu — đúng yêu cầu. Mọi bộ ba hợp lệ đều được tìm thấy từ bất kỳ đỉnh nào của nó. O(N² log N) với N = 2n ≤ 2000.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau(600)+checker+N=2000
- Ghi chú: chuan hoa huong quanh tung diem

## File

- `BALLGMVN.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2014/Bai4_ballgmvn 300
```
