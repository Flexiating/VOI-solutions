# VOI 24 Bài 1 - Ba đường truyền điện

Đề bài: [https://oj.vnoi.info/problem/voi24_three](https://oj.vnoi.info/problem/voi24_three) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tăng trạm t ở (r, c) thêm D: cấu hình nào phủ trạm t (chứa hàng r hoặc cột c) thì tăng đúng D, cấu hình khác giữ nguyên. Vì vậy đáp án mới = max(đáp án cũ, X + D) với X = cấu hình tốt nhất (theo trọng số cũ) chứa hàng r hoặc cột c. Chỉ cần tính bestWithRow[r] cho mọi hàng; đổi vai hàng/cột để có bestWithCol.

Với hàng r có ba dạng: r + 2 hàng (lấy top hàng), r + 2 cột (top 2 cột theo colSum − w(r, c)), r + 1 hàng + 1 cột. Dạng cuối: với mỗi cột c' giữ top 3 hàng theo rowSum − w(r', c') (duyệt hàng theo tổng giảm dần, dừng khi gặp đủ hàng không có trạm ở c'). Cột có trạm ở hàng r tính trực tiếp; cột không có trạm ở hàng r dùng danh sách cột sắp theo giá trị tốt nhất và con trỏ nhảy qua các cột mà hàng tốt nhất chính là r. Thêm tối đa 3 hàng/cột ảo rỗng.

- Sub 1: thử mọi bộ 3 đường cho mỗi phương án.

- Sub 2–6: cách trên, O((M + Q) log M).

## Trạng thái

- Subtask có code: `sub1,sub6`
- Đã kiểm tra: mau+trau(400+300 thua)+lon 0.52s
- Ghi chú: bestWithRow

## File

- `THREE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2024/Bai1_voi24_three 300
```
