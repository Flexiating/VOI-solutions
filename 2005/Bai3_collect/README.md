# VOI 05 Bài 3 - Bộ sưu tập

Đề bài: [https://oj.vnoi.info/problem/collect](https://oj.vnoi.info/problem/collect) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Mỗi loại tiền chỉ từ 0 đến 4 đồng nên chỉ có 5³ = 125 trạng thái. BFS từ bộ ban đầu, mỗi cạnh là một lần đổi hợp lệ: đủ tiền để đưa gói, và sau khi đổi không loại nào vượt quá 4. Không đi tiếp từ bộ đã có giá trị (luật cấm đổi tiếp) và không đi quá K bước. In các bộ có giá trị tới được theo thứ tự từ điển cùng khoảng cách BFS, hoặc −1 nếu không có bộ nào. Các quy tắc được đọc tới hết file.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau DFS(600)
- Ghi chú: BFS 125 trang thai; doc quy tac toi het file

## File

- `COLLECT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2005/Bai3_collect 300
```
