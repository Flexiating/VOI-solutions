# VOI 25 Bài 5 - Hai dãy số

Đề bài: [https://oj.vnoi.info/problem/voi25_tseq](https://oj.vnoi.info/problem/voi25_tseq) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dãy B luôn gồm các đoạn số liên tiếp (mỗi lần cắt từ A là một đoạn [lo, lo + K − 1]). Lưu B bằng treap ẩn theo vị trí, mỗi nút là một đoạn (lo, len), giữ tổng độ dài và tổng giá trị (tổng đoạn tính bằng công thức cấp số cộng). Cần biết vị trí của giá trị X: map từ đầu đoạn → nút, rồi đi lên theo con trỏ cha để tính thứ hạng. Khi tách treap giữa một đoạn thì cắt nút đó làm hai.

- Sub 1: mô phỏng trực tiếp bằng vector.

- Sub 2: danh sách các đoạn, mỗi thao tác O(Q).

- Sub 3–5: treap ẩn như trên, mỗi thao tác O(log).

## Trạng thái

- Subtask có code: `sub1,sub2,sub5`
- Đã kiểm tra: mau+trau(400x3)+lon 0.97s
- Ghi chú: treap doan

## File

- `TSEQ.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2025/Bai5_voi25_tseq 300
```
