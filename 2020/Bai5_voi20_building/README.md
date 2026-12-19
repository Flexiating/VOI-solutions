# VOI 20 Bài 5 - Tòa nhà

Đề bài: [https://oj.vnoi.info/problem/voi20_building](https://oj.vnoi.info/problem/voi20_building) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Hai toà nhà liền kề khi cạnh phải của toà này nằm trên cùng đường x với cạnh trái của toà kia và hai đoạn y giao nhau (kể cả chỉ một điểm, tức chạm góc), hoặc tương tự với cạnh trên/cạnh dưới. Gom các cạnh theo toạ độ; trên mỗi đường các đoạn cùng loại rời nhau (chỉ có thể chạm đầu mút) nên với mỗi đoạn chặt nhị phân rồi duyệt các đoạn giao. Khử cạnh trùng (cặp chạm góc được thấy hai lần), số cạnh O(n).

Lối đi độc đạo là cầu. Tìm cầu bằng DFS không đệ quy (low/tin); với cầu (cha u, con v): d_v = kích thước cây con v, d_u = kích thước thành phần − d_v. In min |d_u − d_v|, hoặc −1. O(n log n).

Sub 1: xét mọi cặp.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau xoa tung canh(600x2)+lon
- Ghi chú: cau

## File

- `BUILDING.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2020/Bai5_voi20_building 300
```
