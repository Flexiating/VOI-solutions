# VOI 14 Bài 2 - Dãy con chung bội hai dài nhất

Đề bài: [https://oj.vnoi.info/problem/lcs2x](https://oj.vnoi.info/problem/lcs2x) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Giống bài dãy con chung tăng dài nhất (LCIS). dp[j] = độ dài dãy dài nhất kết thúc tại b_j. Với mỗi a_i, quét j từ trái sang phải và giữ best = max dp[j'] với j' < j và 2·b_j' ≤ a_i; nếu a_i = b_j thì dp[j] = max(dp[j], best + 1). O(mn) mỗi bộ.

Bẫy: số 0 thỏa 2·0 ≤ 0, nên khi cập nhật best phải dùng giá trị dp[j] TRƯỚC khi sửa ở lượt a_i này, nếu không một số 0 của A bị dùng hai lần.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau bitmask(600)
- Ghi chú: kieu LCIS O(mn)

## File

- `LCS2X.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2014/Bai2_lcs2x 300
```
