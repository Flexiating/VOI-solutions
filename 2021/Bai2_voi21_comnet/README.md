# VOI 21 Bài 2 - Mạng truyền thông

Đề bài: [https://oj.vnoi.info/problem/voi21_comnet](https://oj.vnoi.info/problem/voi21_comnet) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Số kênh ít nhất là số cạnh của cây Steiner (hợp các đường đi) của k đỉnh. Quy hoạch động trên cây: f[v][j][s] = số cách chọn j đỉnh trong cây con v sao cho hợp các đường đi tới v có s cạnh; ghép con c bằng tích chập theo (j, s), con c được cộng thêm cạnh (v, c).

Mỗi tập được đếm đúng một lần tại đỉnh cao nhất t của cây Steiner: cnt[s] += f[t][k][s] − Σ_con g[c][k][s] (bỏ các tập nằm gọn trong một cây con mà t không được chọn). Đáp số Σ cnt[s] với s ∈ [a, b]. O(n² k²).

Sub 1 (k = 2): BFS từ mọi đỉnh.

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau(400x2)+lon
- Ghi chú: DP cay Steiner

## File

- `COMNET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2021/Bai2_voi21_comnet 300
```
