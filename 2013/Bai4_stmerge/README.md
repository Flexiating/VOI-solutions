# VOI 13 Bài 4 - Trộn xâu

Đề bài: [https://oj.vnoi.info/problem/stmerge](https://oj.vnoi.info/problem/stmerge) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

dp[i][j][s] = chi phí nhỏ nhất khi đã dùng i ký tự đầu của X và j ký tự đầu của Y, ký tự cuối lấy từ X (s = 0) hoặc từ Y (s = 1). Chỉ tốn chi phí khi đổi xâu: thêm x_i sau y_j tốn c(x_i, y_j), thêm y_j sau x_i cũng tốn c(x_i, y_j). Dùng mảng cuốn theo i: O(mn) thời gian và O(n) bộ nhớ cho DP. Dữ liệu tới 10^6 số mỗi bộ nên đọc bằng fread.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau bitmask(500)+1000x1000
- Ghi chú: DP 2 trang thai

## File

- `STMERGE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2013/Bai4_stmerge 300
```
