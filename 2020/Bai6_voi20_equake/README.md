# VOI 20 Bài 6 - Động đất

Đề bài: [https://oj.vnoi.info/problem/voi20_equake](https://oj.vnoi.info/problem/voi20_equake) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Chênh lệch nhỏ nhất: mỗi thành phố có base = ⌊P/n⌋ người, đúng r = P mod n thành phố có thêm 1 người. Khi đã chọn các thành phố "thêm 1", lượng người qua cạnh (v, cha) là |tổng p trong cây con − base·sz − e_v| (e_v = số "thêm 1" trong cây con), chi phí cạnh = ⌈lượng/c⌉·d. Quy hoạch động cái túi trên cây dp[v][e] (O(n²) nhờ giới hạn theo kích thước cây con), rồi truy vết để biết e_v.

Kế hoạch: mỗi cạnh có lượng khác 0 chỉ vận chuyển một lần; sắp các cạnh có hướng theo thứ tự tô-pô (một thành phố nhận hết rồi mới gửi), nên lúc gửi luôn đủ người vì số người cuối cùng ≥ 0.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau moi tap(500)+checker ke hoach+lon
- Ghi chú: DP cai tui tren cay

## File

- `EQUAKE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2020/Bai6_voi20_equake 300
```
