# VOI 20 Bài 1 - Phần thưởng

Đề bài: [https://oj.vnoi.info/problem/voi20_bonus](https://oj.vnoi.info/problem/voi20_bonus) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sau mỗi bước, hàng còn lại luôn là một đoạn liên tiếp [l, r]. Quy hoạch động dp[l][r][j] = tiền lớn nhất khi còn phải chọn j cặp từ đoạn [l, r]; chuyển: bỏ thẻ đầu, bỏ thẻ cuối, chọn hai thẻ đầu, hai thẻ cuối, hoặc thẻ đầu với thẻ cuối (cộng |hiệu|). Tính theo độ dài đoạn, chỉ giữ ba lớp gần nhất. O(n² k). Một lời giải chung cho mọi sub.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau de quy(400)+lon
- Ghi chú: DP doan

## File

- `BONUS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2020/Bai1_voi20_bonus 300
```
