# VOI 15 Bài 1 - Ruộng bậc thang

Đề bài: [https://oj.vnoi.info/problem/tfield](https://oj.vnoi.info/problem/tfield) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Các biên ngoài lồng nhau nên sắp đa giác theo diện tích tăng dần là đúng thứ tự từ trong ra ngoài; khoang thứ i là vành giữa đa giác i và i − 1, diện tích khoang = hiệu hai diện tích. Diện tích tính bằng công thức shoelace với số nguyên (nhân đôi, __int128), in ra X/2 với một chữ số thập phân là chính xác.

Vùng cùng màu là một đoạn các khoang liên tiếp (khoang trong cùng là đa giác đầy). Với mỗi màu c, dùng hai con trỏ: giữ cửa sổ có tối đa k khoang khác màu c, tổng diện tích cửa sổ = tổng tiền tố. O(m² + tổng số đỉnh) với m ≤ 1000.

Sub 1, 2 là trường hợp riêng (hình chữ nhật, tam giác) của cùng cách làm.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau thu moi tap doi mau(500)
- Ghi chú: sap theo dien tich + hai con tro

## File

- `TFIELD.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2015/Bai1_tfield 300
```
