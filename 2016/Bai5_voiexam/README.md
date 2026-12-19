# VOI 16 Bài 5 - Tạo đề thi

Đề bài: [https://oj.vnoi.info/problem/voiexam](https://oj.vnoi.info/problem/voiexam) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Mỗi biểu thức có tối đa 4 toán hạng nên chỉ có tối đa 5 cách đặt ngoặc (số Catalan), mỗi cách cho một giá trị. Giá trị có thể tới 1e24 nên tính bằng __int128.

Bài toán thành ghép cặp hai phía: bên trái là n biểu thức, bên phải là các giá trị khác nhau, nối biểu thức với các giá trị nó tạo được. Dùng thuật toán Kuhn (đường tăng); nếu ghép đủ n cặp thì in cách đặt ngoặc tương ứng, ngược lại in NO SOLUTION. Mỗi biểu thức có ≤ 5 cạnh nên rất nhanh.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau quay lui(500)+checker cu phap/gia tri
- Ghi chú: ghep cap Kuhn

## File

- `VOIEXAM.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2016/Bai5_voiexam 300
```
