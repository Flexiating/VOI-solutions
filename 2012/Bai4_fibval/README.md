# VOI 12 Bài 4 - Bản vanxơ Fibonacci

Đề bài: [https://oj.vnoi.info/problem/fibval](https://oj.vnoi.info/problem/fibval) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Nốt nhạc chỉ phụ thuộc F_i mod 7, và dãy F_i mod 7 tuần hoàn với chu kỳ 16 (chu kỳ Pisano của 7).

Với đoạn ngắn (L ≤ 400), duyệt thẳng: với mỗi chu kỳ p, tìm các đoạn dài nhất có s[i] = s[i+p] liên tiếp; độ dài r + p làm tròn xuống bội của p, nếu ≥ 2p thì là một đoạn có tính chu kỳ. O(L²).

Với đoạn dài, theo định lý Fine–Wilf chỉ các chu kỳ là bội của 16 còn đúng, nên đáp án là 16·⌊L/16⌋. Công thức đã được kiểm tra khớp với cách duyệt cho mọi L từ 65 đến 400 và mọi vị trí bắt đầu.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(400)+tu kiem cong thuc L 65..400
- Ghi chú: chu ky Pisano 16 + Fine-Wilf

## File

- `FIBVAL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2012/Bai4_fibval 300
```
