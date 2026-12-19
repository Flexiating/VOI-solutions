# VOI 23 Bài 3 - Năng lượng tối thiểu

Đề bài: [https://oj.vnoi.info/problem/voi23_robot](https://oj.vnoi.info/problem/voi23_robot) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sân không có vật cản, nên khoảng cách là Manhattan. Chỉ cần xét các cột có trạm. Gọi gL_p[r] là khoảng cách từ ô (r, p) tới trạm gần nhất ở các cột ≤ p: gL_p = min(own_p, gL_cột trước + khoảng cách hai cột), với own_p là khoảng cách tới trạm cùng cột (≤ W − 1). Tương tự gR từ phải sang.

Vì own_p ≤ W − 1, một cột cách p từ W trở lên không bao giờ ảnh hưởng tới gL_p. Nên mỗi lần thêm/bỏ trạm ở cột c chỉ cần tính lại gL cho các cột trong [c, c + W] và gR cho [c − W, c].

Giữa hai cột có trạm liên tiếp p < q (D = q − p), ở hàng r giá trị lớn nhất là max_t min(x + t, y + D − t) với x = gL_p[r], y = gR_q[r] (có công thức đóng). Lưu giá trị của mỗi cặp kề nhau trong multiset; cộng thêm hai phần ở đầu và cuối sân. Mỗi truy vấn O(W² + W log N).

Sub 3: BFS nhiều nguồn trên lưới mỗi lần.

## Trạng thái

- Subtask có code: `sub3,sub6`
- Đã kiểm tra: mau+trau(500x2)+doi chieu W=15 L=200 (40 bo)+lon 0.4s
- Ghi chú: profile cot + multiset

## File

- `ROBOT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2023/Bai3_voi23_robot 300
```
