# VOI 22 Bài 4 - Đoạn số

Đề bài: [https://oj.vnoi.info/problem/voi22_sseq](https://oj.vnoi.info/problem/voi22_sseq) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quét b tăng dần. Gọi f(a) = tổng trọng số các đoạn có a ≤ L và R ≤ b. Khi b chạy tới R của đoạn (L, R, w) thì cộng w cho mọi a ≤ L. Sau khi thêm hết các đoạn cùng R, lấy max toàn bộ f bằng cây phân đoạn (cộng đoạn, lấy max). Đáp số tối thiểu là 0 (chọn cặp (a, b) không chứa đoạn nào). O(n log C).

Sub 1–2: thử mọi a trong các L, quét đoạn theo R.

## Trạng thái

- Subtask có code: `sub2,sub4`
- Đã kiểm tra: mau+trau(500x2)+lon
- Ghi chú: segtree quet

## File

- `SSEQ.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2022/Bai4_voi22_sseq 300
```
