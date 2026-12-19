# VOI 09 Bài 1 - Trò chơi với băng số

Đề bài: [https://oj.vnoi.info/problem/linegame](https://oj.vnoi.info/problem/linegame) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quy hoạch động một lượt qua dãy với hai trạng thái: fp = điểm lớn nhất khi số ô đã chọn là lẻ (ô cuối mang dấu +), fm = khi số ô đã chọn là chẵn (ô cuối mang dấu −). Gặp a_i: fp mới = max(fp, a_i, fm + a_i), fm mới = max(fm, fp − a_i). O(n), đọc bằng fread vì n tới 10^6.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau bitmask(500)
- Ghi chú: DP 2 trang thai

## File

- `LINEGAME.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2009/Bai1_linegame 300
```
