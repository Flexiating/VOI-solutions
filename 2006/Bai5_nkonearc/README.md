# VOI 06 Bài 5 - Mạng máy tính

Đề bài: [https://oj.vnoi.info/problem/nkonearc](https://oj.vnoi.info/problem/nkonearc) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Gom các thành phần liên thông mạnh (Tarjan) thành một DAG. Mạng hầu như thông suốt khi và chỉ khi DAG này là một đường C1 → C2 → … → Ck. Thêm một kênh từ một máy bất kỳ của Ck (thành phần không có cung ra) tới một máy bất kỳ của C1 (thành phần không có cung vào) sẽ tạo vòng qua mọi thành phần, nên mạng trở thành thông suốt. Vì vậy câu trả lời luôn là YES. O(n + m).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau them moi canh(400)+checker
- Ghi chú: SCC chuoi -> luon YES, noi cuoi ve dau

## File

- `NKONEARC.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2006/Bai5_nkonearc 300
```
