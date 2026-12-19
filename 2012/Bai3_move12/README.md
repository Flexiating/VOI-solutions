# VOI 12 Bài 3 - Điều động

Đề bài: [https://oj.vnoi.info/problem/move12](https://oj.vnoi.info/problem/move12) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Chặt nhị phân thời điểm T. Trong thời gian T, cảnh sát hàng i đi được tối đa ⌊T / t_i⌋ cạnh, nên có thể đứng ở mọi cột trong đoạn [c_i − ⌊T/t_i⌋, c_i + ⌊T/t_i⌋] (cắt theo [1, n]).

Kiểm tra có thể ghép mỗi cột với một cảnh sát khác nhau hay không bằng tham lam: duyệt cột tăng dần, đưa vào heap các đoạn có đầu trái ≤ cột (heap sắp theo đầu phải), bỏ các đoạn đã hết hạn và gán cho cột đoạn có đầu phải nhỏ nhất. O(n log n · log(n·max t)).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau hoan vi(500)+n=1e4
- Ghi chú: chat nhi phan + tham lam heap

## File

- `MOVE12.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2012/Bai3_move12 300
```
