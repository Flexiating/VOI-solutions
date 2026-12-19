# VOI 07 Bài 2 - Siêu thị may mắn

Đề bài: [https://oj.vnoi.info/problem/qbmarket](https://oj.vnoi.info/problem/qbmarket) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Bài toán đếm số cách của balo có giới hạn số lượng: dp[v] = số cách mua với tổng tiền v. Thêm mặt hàng (c, m): dp_mới[v] = dp[v] + dp[v−c] + … + dp[v−m·c]. Với mỗi số dư r theo mod c, duyệt v = r, r+c, … và giữ tổng trượt của m+1 giá trị gần nhất. O(n·s) ≈ 5·10^7.

Đề không cho lấy dư nên số cách được lưu bằng long long, giả định đáp án vừa 64 bit.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(500)+n=500 s=1e5
- Ghi chú: balo dem tong truot; long long, gia su vua 64 bit

## File

- `QBMARKET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2007/Bai2_qbmarket 300
```
