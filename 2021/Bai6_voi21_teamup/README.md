# VOI 21 Bài 6 - Chia nhóm

Đề bài: [https://oj.vnoi.info/problem/voi21_teamup](https://oj.vnoi.info/problem/voi21_teamup) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Mỗi nhân viên cho một cạnh (i, p_i, w_i), nên mỗi thành phần liên thông có đúng một chu trình. Chia được hai nhóm ⇔ đồ thị hai phía ⇔ không còn chu trình lẻ. Giả định 0: cộng cạnh nhỏ nhất của mỗi chu trình lẻ.

Thêm cạnh (u, v, t):

- khác thành phần: đáp số không đổi;

- cùng cây treo (cùng gốc trên chu trình): chu trình mới D (qua LCA) không chung cạnh với chu trình cũ, xử lý độc lập: thêm min cạnh trên D nếu D lẻ;

- khác gốc a, b: thành đồ thị theta với ba đường P1 = (u → a) + cạnh mới + (v → b) và hai cung P2, P3 của chu trình. Chi phí = 0 nếu ba độ dài cùng tính chẵn lẻ; hoặc bỏ cạnh nhỏ nhất của P_i nếu hai đường còn lại tạo chu trình chẵn; hoặc bỏ hai cạnh trên hai đường khác nhau.

Min trên đường lên gốc dùng nhảy nhị phân, min trên cung dùng bảng thưa trên chu trình nhân đôi. O((n + m) log n).

Sub 1–2 (m = 0): chỉ giả định 0.

## Trạng thái

- Subtask có code: `sub12,sub5`
- Đã kiểm tra: mau+trau moi tap canh(500x2)+lon
- Ghi chú: do thi ham + theta

## File

- `TEAMUP.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2021/Bai6_voi21_teamup 300
```
