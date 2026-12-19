# VOI 14 Bài 3 - Mạng truyền thông

Đề bài: [https://oj.vnoi.info/problem/aznet](https://oj.vnoi.info/problem/aznet) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Chi phí chỉ phụ thuộc k = số kênh A trong cây: a_k + b_(n−1−k) (coi a_0 = b_0 = 0). Theo tính chất matroid, các giá trị k làm được tạo thành một đoạn liên tục [kmin, kmax]: kmax = số cạnh khi dựng cây khung chỉ bằng cạnh A trước (Kruskal ưu tiên A); kmin = số cạnh A phải thêm khi đã dùng hết cạnh B trước.

Chọn k tốt nhất trong đoạn. Dựng cây có đúng k cạnh A: lấy các cạnh A bắt buộc (những cạnh A được thêm ở lượt ưu tiên B), thêm các cạnh A khác (không tạo chu trình) cho đủ k, rồi lấp đầy bằng cạnh B. O(m α(n)).

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau tap con(600)+checker
- Ghi chú: matroid: doan [kmin,kmax]

## File

- `AZNET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2014/Bai3_aznet 300
```
