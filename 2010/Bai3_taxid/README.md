# VOI 10 Bài 3 - Mã số thuế

Đề bài: [https://oj.vnoi.info/problem/taxid](https://oj.vnoi.info/problem/taxid) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Cục p thuộc nhóm g = ⌈p/2⌉. Nhóm g gồm các số trong [1, n] có chữ số lớn nhất (hệ 36) thuộc [c_(g−1), c_g); nhóm cuối dùng c = 36. Cục lẻ lấy số nhỏ thứ q, cục chẵn lấy số lớn thứ q (tức nhỏ thứ tổng − q + 1).

cnt(X, c) = số x ≤ X có mọi chữ số < c, tính bằng duyệt chữ số như quy hoạch động chữ số. Số phần tử nhóm trong [1, X] = cnt(X, c_g) − cnt(X, c_(g−1)), tăng theo X, nên chặt nhị phân tìm X nhỏ nhất có đủ thứ tự cần tìm, rồi in X ở hệ 36.

Ví dụ của đề có m = 5 nhưng chỉ cho một số c, nên chương trình đọc các c tới hết dữ liệu thay vì tin vào k = ⌊(m−1)/2⌋.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau liet ke(500)
- Ghi chú: dem chu so + chat nhi phan; doc c den het file

## File

- `TAXID.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2010/Bai3_taxid 300
```
