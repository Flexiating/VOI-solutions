# VOI 24 Bài 4 - Sản xuất gỗ

Đề bài: [https://oj.vnoi.info/problem/voi24_wpro](https://oj.vnoi.info/problem/voi24_wpro) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Thứ tự được giữ nguyên, nên thành phẩm là một cách chia tổng độ dài S thành các đoạn L1, L2. Gọi F là tập chỗ nối của thành phẩm, B là N − 1 chỗ nối gốc. Số lần cắt = |F \ B|, số lần dán = |B \ F|. Quy hoạch động trên các chỗ nối gốc được giữ lại (thuộc cả F và B): dp[j] = min dp[i] + C·(số thanh ít nhất ghép đúng độ dài pre[j] − pre[i]) − (C + D). Số thanh ít nhất tìm bằng Euclid mở rộng: dùng nhiều thanh dài nhất có thể. O(N²).

- Sub 2: thử mọi tập chỗ nối khi tổng độ dài ≤ 20.

- Các sub còn lại: quy hoạch động trên.

## Trạng thái

- Subtask có code: `sub2,sub7`
- Đã kiểm tra: mau(3)+trau Dijkstra trang thai(300x2)
- Ghi chú: DP + extgcd

## File

- `WPRO.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2024/Bai4_voi24_wpro 300
```
