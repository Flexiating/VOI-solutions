# VOI 06 Bài 6 - Đường đi trên lưới

Đề bài: [https://oj.vnoi.info/problem/nkpath](https://oj.vnoi.info/problem/nkpath) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quy hoạch động theo thứ tự ô (dòng rồi cột): dp[p][q] = số cách di chuyển bắt đầu ở cột 1 và kết thúc tại (p, q) = [q = 1] + Σ dp[i][j] trên các ô (i, j) ≠ (p, q) với i ≤ p, j ≤ q, j < n và gcd(a_ij, a_pq) > 1. Đáp án = tổng dp trên cột n, lấy dư cho 10^9.

Số cặp ô khoảng (mn)²/4 ≈ 2.5·10^7 phép gcd, vừa với giới hạn 7.5 giây.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau DFS(400)+100x100 0.09s
- Ghi chú: DP dem duong gcd

## File

- `NKPATH.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2006/Bai6_nkpath 300
```
