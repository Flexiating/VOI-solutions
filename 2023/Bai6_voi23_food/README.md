# VOI 23 Bài 6 - Canh tác lương thực

Đề bài: [https://oj.vnoi.info/problem/voi23_food](https://oj.vnoi.info/problem/voi23_food) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Điều kiện quản lý nghĩa là tập vùng canh tác là một cây con chứa gốc. Xếp đỉnh theo thứ tự DFS; dp[i][r] = chi phí nhỏ nhất để lấy thêm ít nhất r tấn từ các đỉnh thứ i..N:

- bỏ đỉnh i (bỏ luôn cả cây con, nhảy tới i + sz): dp[i + sz][r];

- dùng k thửa (1 ≤ k ≤ Q): dp[i + 1][max(0, r − k·W)] + k²·C.

Với mỗi số dư r mod W, chuyển thứ hai là tích chập min-cộng với hàm lồi k²·C, nên điểm tối ưu đơn điệu: chia để trị, O(S log S) mỗi đỉnh. Trường hợp r − k·W ≤ 0 tách riêng (chọn k nhỏ nhất đủ). Đáp số dp[1][S].

Sub 2: thử mọi k.

## Trạng thái

- Subtask có code: `sub2,sub6`
- Đã kiểm tra: mau+trau(500x2)+doi chieu sub2 (N=300,S=500)+lon 0.15s
- Ghi chú: DP DFS order + D&C

## File

- `FOOD.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2023/Bai6_voi23_food 300
```
