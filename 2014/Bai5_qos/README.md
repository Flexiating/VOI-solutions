# VOI 14 Bài 5 - Chất Lượng Dịch Vụ

Đề bài: [https://oj.vnoi.info/problem/qos](https://oj.vnoi.info/problem/qos) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tính d[v] = độ trễ nhỏ nhất từ v tới t (Dijkstra trên đồ thị ngược). Với cạnh v→w, gọi phí dư r = c + d[w] − d[v] ≥ 0; một đường từ 1 tới t thỏa QoS ⇔ tổng phí dư ≤ Cmin. Mọi chu trình có ít nhất 2 cạnh nên tốn ≥ 2·Cmin > Cmin, vì vậy các đường thỏa mãn đều là đường đơn.

cnt[v][s] = số đường từ v tới t còn phí dư s (s ≤ Cmin < 100), chặn trên ở k + 1 để không tràn số. Cạnh có r = 0 tạo thành DAG nên với mỗi s, xử lý các đỉnh theo thứ tự tô-pô ngược của DAG đó. O(m·Cmin).

Lấy đường thứ k: từ đỉnh 1, xét các đỉnh kề theo chỉ số tăng dần; nếu k ≤ cnt của nhánh thì đi vào, ngược lại trừ k đi và xét nhánh tiếp theo. Đường kết thúc ngay khi tới t (tiền tố đứng trước).

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau DFS(600)+lon
- Ghi chú: phi du + dem DP + di theo k

## File

- `QOS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2014/Bai5_qos 300
```
