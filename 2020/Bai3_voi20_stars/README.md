# VOI 20 Bài 3 - Các chòm sao

Đề bài: [https://oj.vnoi.info/problem/voi20_stars](https://oj.vnoi.info/problem/voi20_stars) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sau d ngày, chòm sao s quay tổng cộng (r_s · d) mod 360 độ quanh ngôi sao 1 (quay 90° theo chiều kim đồng hồ: (dx, dy) → (dy, −dx)).

Đa giác chuẩn đi qua mọi ngôi sao là duy nhất: trên mỗi đường x = const, sắp các đỉnh theo y rồi ghép (1–2), (3–4), … thành cạnh dọc; tương tự với cạnh ngang. Đi vòng xen kẽ ngang/dọc để có thứ tự đỉnh, đổi chiều nếu diện tích có dấu âm.

Diện tích phủ = diện tích hợp các đa giác. Quét theo x: với đa giác ngược chiều kim đồng hồ, cạnh dọc đi xuống là biên trái (+1), đi lên là biên phải (−1) trên đoạn y của nó. Cây phân đoạn cộng đoạn, giữ min và số lượng min để biết độ dài được phủ (> 0) sau mỗi mốc x.

Sub 1–2 (hình chữ nhật): hợp hình chữ nhật với cây "đếm phủ" quen thuộc.

## Trạng thái

- Subtask có code: `sub12,sub4`
- Đã kiểm tra: mau+trau dem o(500x2)+lon
- Ghi chú: dung lai da giac + quet

## File

- `STARS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2020/Bai3_voi20_stars 300
```
