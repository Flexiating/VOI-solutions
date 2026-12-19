# VOI 26 Bài 1 - Dãy đèn

Đề bài: [https://oj.vnoi.info/problem/voi26_light](https://oj.vnoi.info/problem/voi26_light) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Các đèn cùng trạng thái là như nhau, nên chỉ cần nhớ số đèn đang vàng (n1) và đỏ (n2) trong đoạn; số đèn tắt là phần còn lại. Mỗi thao tác chọn X đèn xoay thuận và Y đèn xoay ngược, chỉ cần biết lấy bao nhiêu đèn từ mỗi lớp, nên có ít bước chuyển (gộp các bước trùng nhau).

- Sub 1: BFS trên toàn bộ 3^len trạng thái.

- Sub 2, 3: BFS trên (n1, n2) từ trạng thái của từng truy vấn.

- Sub 4: nhận xét khi có từ 7 đèn tắt trở lên thì thêm đèn tắt không đổi đáp án (kiểm bằng máy với độ dài ≤ 90). Nên chỉ cần nhớ z = min(số đèn tắt, 20) và làm MỘT lần BFS ngược từ mọi trạng thái (z, 0, 0) trên đồ thị (z, n1, n2). Mỗi truy vấn trả lời O(1) bằng tổng tiền tố.

## Trạng thái

- Subtask có code: `sub1,sub23,sub4`
- Đã kiểm tra: mau+trau(300x4)+test lon 0.4s
- Ghi chú: sub4: BFS chung, z<=20 (kiem bang may)

## File

- `LIGHT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2026/Bai1_voi26_light 300
```
