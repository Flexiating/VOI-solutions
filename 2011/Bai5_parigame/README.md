# VOI 11 Bài 5 - Trò chơi chẵn lẻ

Đề bài: [https://oj.vnoi.info/problem/parigame](https://oj.vnoi.info/problem/parigame) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Trạng thái trò chơi là bảng con gồm r dòng đầu và c cột đầu. Từ (r, c) có thể đi tới (r−1, c) nếu dòng r (trên c cột) có tổng chẵn, hoặc tới (r, c−1) nếu cột c (trên r dòng) có tổng chẵn. Hai điều kiện thắng trong đề đều có nghĩa là đối thủ không còn nước đi (bảng rỗng hoặc dòng cuối và cột cuối đều lẻ), nên đây là trò chơi "ai hết nước đi thì thua".

win[r][c] = có nước đi tới một trạng thái thua; trạng thái có r = 0 hoặc c = 0 là thua. Chỉ cần tính chẵn lẻ tổng tiền tố theo dòng và theo cột. O(n²) mỗi bộ, đọc bằng fread.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau de quy(500)
- Ghi chú: tro choi het nuoc thi thua, DP chan le

## File

- `PARIGAME.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2011/Bai5_parigame 300
```
