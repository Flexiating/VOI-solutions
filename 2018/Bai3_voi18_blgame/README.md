# VOI 18 Bài 3 - Trò chơi khối hộp

Đề bài: [https://oj.vnoi.info/problem/voi18_blgame](https://oj.vnoi.info/problem/voi18_blgame) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Trạng thái của khối hộp = ô góc trái trên + cách đặt (kích thước theo hàng R, theo cột C, chiều cao H) — 6 hoán vị của (a, b, c), tổng cộng ≤ 6·m·n trạng thái. BFS từ trạng thái ban đầu.

Đẩy: tịnh tiến 1 ô. Lật xuống: (R, C, H) → (H, C, R), hàng đầu mới = i + R; lật lên: hàng đầu mới = i − H; lật phải/trái tương tự với C. Một trạng thái hợp lệ nếu nằm trong lưới và không chứa ô đỏ (kiểm tra O(1) bằng mảng cộng dồn).

Số ô xanh = số ô thuộc hợp các mặt đáy của mọi trạng thái đến được: cộng từng hình chữ nhật vào mảng hiệu 2 chiều rồi đếm ô > 0.

Sub 1 (khối 1×1×1): BFS trên ô.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau BFS tap o(500x2)+lon 124MB
- Ghi chú: BFS 6 huong dat

## File

- `BLGAME.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2018/Bai3_voi18_blgame 300
```
