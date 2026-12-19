# VOI 06 Bài 4 - Biến đổi bảng

Đề bài: [https://oj.vnoi.info/problem/qbchange](https://oj.vnoi.info/problem/qbchange) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Kiểm tra hai ô nối được: BFS 0-1 trên lưới mở rộng thêm một viền ngoài, trạng thái (ô, hướng, số lần rẽ ≤ 2), chỉ đi qua ô trống hoặc ngoài bảng.

Xóa một cặp chỉ làm thêm ô trống, nên không bao giờ làm hỏng khả năng nối của cặp khác. Vì vậy ký tự còn đúng 2 ô mà nối được thì xóa ngay (bước an toàn). Với ký tự còn 3–4 ô, việc chọn cặp nào ảnh hưởng ô nào còn lại, nên rẽ nhánh theo từng cặp nối được. Nhớ các trạng thái đã duyệt (tập ô còn lại) và cắt nhánh bằng cận trên = đã xóa + Σ 2·⌊số ô còn lại của mỗi ký tự / 2⌋.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau vet can(400)+10x10
- Ghi chú: buoc an toan + re nhanh + nho trang thai

## File

- `QBCHANGE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2006/Bai4_qbchange 300
```
