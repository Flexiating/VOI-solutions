# VOI 16 Bài 3 - Mã thẻ công dân

Đề bài: [https://oj.vnoi.info/problem/idcode](https://oj.vnoi.info/problem/idcode) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Cách đánh số cần tìm chính là thứ tự của thuật toán gán nhãn nếu ở mỗi bước ta luôn cố định đỉnh có nhãn nhỏ nhất theo thứ tự từ điển (một dạng "BFS từ điển"): nhãn của đỉnh là dãy tăng các đỉnh đã cố định kề với nó, và dãy là tiền tố thì đứng trước.

Các nhãn tạo thành cây trie; thứ tự từ điển = thứ tự duyệt tiền thứ tự, con xếp theo khoá tăng. Khi cố định u (số lớn nhất hiện tại), mỗi đỉnh v chưa cố định kề u chuyển từ nút C sang con mới (C, u) — luôn là con cuối của C; đỉnh chưa có nhãn vào nút (u), con cuối của gốc. Tìm nút khác rỗng đầu tiên theo tiền thứ tự bằng cách đi từ gốc, mỗi nút giữ con trỏ tới con đầu tiên còn đỉnh (chỉ tăng). Độ sâu = độ dài nhãn, nên tổng O(n + m).

Lưu ý: thứ tự nhãn tăng CHẶT không phải đồ thị nào cũng có (ví dụ sao 3 lá); lời giải đảm bảo nhãn không giảm.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+checker mo phong nhan(500)+lon 2e6 canh
- Ghi chú: LexBFS trie; chi dam bao nhan KHONG GIAM - neu VNOJ cham chat co the sai

## File

- `IDCODE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2016/Bai3_idcode 300
```
