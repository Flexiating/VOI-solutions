# VOI 10 Bài 1 - Dãy con chung không liền kề dài nhất

Đề bài: [https://oj.vnoi.info/problem/lnacs](https://oj.vnoi.info/problem/lnacs) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Giống dãy con chung dài nhất (LCS), chỉ khác ở bước ghép: dp[i][j] = độ dài lớn nhất khi dùng a_1..a_i và b_1..b_j. Luôn có thể bỏ a_i hoặc b_j: dp[i][j] ≥ max(dp[i−1][j], dp[i][j−1]). Nếu a_i = b_j thì ghép chúng, và phần tử chọn trước đó phải cách ít nhất một vị trí ở cả hai dãy: dp[i][j] = dp[i−2][j−2] + 1. O(mn).

## Trạng thái

- Subtask có code: `sub1`
- Đã kiểm tra: mau+trau bitmask(500)
- Ghi chú: LCS bien the

## File

- `LNACS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2010/Bai1_lnacs 300
```
