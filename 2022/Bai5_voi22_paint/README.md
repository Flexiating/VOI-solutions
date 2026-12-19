# VOI 22 Bài 5 - Phần mềm vẽ

Đề bài: [https://oj.vnoi.info/problem/voi22_paint](https://oj.vnoi.info/problem/voi22_paint) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Các đa giác không có điểm chung nhưng có thể lồng nhau, tạo thành một cây lồng nhau (gốc là bảng vẽ). Vùng tô chứa điểm nằm trong đa giác c (hoặc bảng vẽ) có diện tích = diện tích c − tổng diện tích các con trực tiếp của c.

Tìm c bằng quét đường theo x: giữ các cạnh không thẳng đứng đang cắt đường quét, sắp theo y tại x + ε (so sánh chính xác bằng __int128, hoà thì so độ dốc). Với điểm cần hỏi, lấy cạnh ngay phía trên: nếu là cạnh thuộc chuỗi trên của đa giác P thì điểm nằm trong P; nếu thuộc chuỗi dưới thì điểm nằm trong cha của P. Cha của mỗi đa giác tính tương tự tại đỉnh trái nhất của nó (bỏ qua cạnh của chính nó). Thứ tự sự kiện cùng x: xoá cạnh, thêm cạnh, tìm cha, trả lời truy vấn; xoá bằng iterator vì sau đỉnh phải hai cạnh có thể đổi thứ tự. O((nm + Q) log n).

Sub 1–2: kiểm tra trực tiếp điểm trong đa giác lồi.

## Trạng thái

- Subtask có code: `sub2,sub4`
- Đã kiểm tra: mau+trau tap chua diem(600x2)+lon 0.4s
- Ghi chú: quet duong dinh vi diem

## File

- `PAINT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2022/Bai5_voi22_paint 300
```
