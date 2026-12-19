# VOI 25 Bài 1 - Người giao hàng

Đề bài: [https://oj.vnoi.info/problem/voi25_ship](https://oj.vnoi.info/problem/voi25_ship) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quy hoạch động theo thứ tự nhiệm vụ: dp[v] = tổng thưởng lớn nhất khi đang đứng ở đảo v (ban đầu chỉ dp[1] = 0). Nhiệm vụ (U, V) chỉ làm được nếu đang ở U: dp[V] = max(dp[V], dp[U] + max trọng số trên đường U → V). Đáp án là max dp.

- Sub 1, 2, 4 (K ≤ 100): đi từng đỉnh trên đường để lấy max.

- Sub 3, 5: nhảy nhị phân (binary lifting) giữ max trên 2^j bước, mỗi truy vấn O(log N).

## Trạng thái

- Subtask có code: `sub124,sub5`
- Đã kiểm tra: mau+trau(400x2)+lon 0.04s
- Ghi chú: binary lifting

## File

- `SHIP.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2025/Bai1_voi25_ship 300
```
