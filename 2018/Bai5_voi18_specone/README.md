# VOI 18 Bài 5 - Người đặc biệt

Đề bài: [https://oj.vnoi.info/problem/voi18_specone](https://oj.vnoi.info/problem/voi18_specone) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Vì được chọn thứ tự tin nhắn, một người trở thành đặc biệt ngay khi đã nhắn với ít nhất K người (khác nhau) đã đặc biệt: xếp các tin nhắn đó sau thời điểm những người kia đặc biệt. Thêm người đặc biệt chỉ giúp người khác, nên tập lớn nhất là bao đóng lan truyền.

Đổi tên thành số (map), bỏ tin nhắn trùng giữa cùng hai người. Hàng đợi: khi u đặc biệt, tăng bộ đếm của các bạn của u; ai đạt K thì vào hàng đợi. In số lượng và tên đã sắp xếp. O((N + M) log).

Sub 1 (K = 1): BFS từ các người đặc biệt.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau lap den on dinh(500x2)
- Ghi chú: lan truyen dem K

## File

- `SPECONE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2018/Bai5_voi18_specone 300
```
