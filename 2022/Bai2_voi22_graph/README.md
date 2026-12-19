# VOI 22 Bài 2 - Đặc trưng đồ thị

Đề bài: [https://oj.vnoi.info/problem/voi22_graph](https://oj.vnoi.info/problem/voi22_graph) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Bậc của đỉnh j = a_j + số đỉnh i > j nối với j. Mỗi đỉnh i > j có a_i ≥ 1 đều có thể chọn nối với j, nên bậc lớn nhất có thể của j là a_j + #{i > j : a_i ≥ 1}. Vậy "mọi đồ thị đều có bậc ≤ b" ⇔ a_j + #{i > j : a_i ≥ 1} ≤ b với mọi j (luôn tồn tại đồ thị vì 0 ≤ a_i ≤ i − 1).

Quy hoạch động từ phải sang trái, trạng thái c = số vị trí phía sau có a_i ≥ 1: ô khuyết điền 0 (giữ c) hoặc một trong min(j − 1, b − c) giá trị dương (c + 1). O(n²).

Sub 1: điền thử mọi cách.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau liet ke do thi(400x2)
- Ghi chú: DP

## File

- `GRAPH.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2022/Bai2_voi22_graph 300
```
