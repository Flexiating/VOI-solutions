# VOI 19 Bài 5 - Thử nghiệm robot

Đề bài: [https://oj.vnoi.info/problem/voi19_robot](https://oj.vnoi.info/problem/voi19_robot) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quy hoạch động "cắm chốt" (plug DP) từng ô trên lưới 3 hàng. Biên gồm 4 cạnh: 3 cạnh ngang (mỗi hàng một cạnh) và cạnh dọc phía trên ô đang xét. Mỗi cạnh trên biên có thể trống, là đầu mở của một đoạn đã nối với S hoặc T (ghi kèm số ô '*' đã dùng, 0 hoặc 1), hoặc là một đầu của đoạn chưa có đầu mút (đoạn đó có hai đầu mở cùng trên biên, đánh số cặp 0/1).

Tại mỗi ô xét: bỏ trống; S/T dùng làm đầu mút (bậc 1: mở đoạn mới, hoặc nhận một đoạn đến — gặp đầu mút khác loại thì hoàn thành một đường); ô '.'/'*' có bậc 2 (đi tiếp, rẽ, mở cặp mới, hoặc nối hai đoạn — cấm tạo chu trình, cấm S–S, T–T, cấm quá 1 sao). Giá trị là số đường đã hoàn thành lớn nhất. Số trạng thái nhỏ (≤ 9^4), O(n · số trạng thái).

Sub 1 (một hàng): ghép tham lam các cặp S/T liền nhau trong mỗi đoạn không có '#'.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau tim moi duong(900x2)+lon
- Ghi chú: plug DP 3 hang

## File

- `ROBOT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2019/Bai5_voi19_robot 300
```
