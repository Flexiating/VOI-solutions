# VOI 12 Bài 5 - Robocon

Đề bài: [https://oj.vnoi.info/problem/robocon](https://oj.vnoi.info/problem/robocon) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Hai robot phải di chuyển liên tục nên chỉ cần biết tập ô mỗi robot có thể đứng đúng tại thời điểm t. Lưu tập đó theo từng hàng dưới dạng bitset các cột.

Robot 1 đi phải, xuống, hoặc xuống-phải: hàng r ở bước sau = (A[r] << 1) | A[r−1] | (A[r−1] << 1), rồi AND với các ô trống. Robot 2 tương tự với phép dịch phải (>> 1). Tăng t cho tới khi có hàng r mà hai tập giao nhau. Mỗi bước O(n²/64), số bước không quá 2n.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau BFS cap(400)+n=500
- Ghi chú: bitset theo hang

## File

- `ROBOCON.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2012/Bai5_robocon 300
```
