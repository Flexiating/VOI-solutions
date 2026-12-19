# VOI 13 Bài 1 - Phần thưởng

Đề bài: [https://oj.vnoi.info/problem/bonus13](https://oj.vnoi.info/problem/bonus13) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Theo định nghĩa trong đề, các quân khống chế "tất cả" ô cùng hàng/cột/chéo, tức là không bị chặn. Khi đó với mỗi loại quân và mỗi ô, tập ô bị khống chế là một mặt nạ 64 bit cố định.

Thử mọi bộ 4 ô trống khác nhau cho Hậu, Xe, Tượng, Mã (≤ 64^4 ≈ 1.7·10^7 bộ). Giá trị = tổng các ô thưởng trong hợp 4 mặt nạ; tính nhanh bằng 4 bảng tra cứu, mỗi bảng ứng với 16 bit. Hợp của các quân đầu được tính dần ở các vòng ngoài.

## Trạng thái

- Subtask có code: `sub1`
- Đã kiểm tra: mau+trau(150)
- Ghi chú: mat na 64 bit; coi quan khong chan nhau (theo dinh nghia de)

## File

- `BONUS13.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2013/Bai1_bonus13 300
```
