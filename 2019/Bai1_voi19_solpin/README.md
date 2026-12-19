# VOI 19 Bài 1 - Năng lượng mặt trời

Đề bài: [https://oj.vnoi.info/problem/voi19_solpin](https://oj.vnoi.info/problem/voi19_solpin) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Lệnh R và D chỉ là dịch vòng cả bảng. Sau tổng cộng X lệnh R và Y lệnh D, ô (i, j) mang giá trị gốc của ô ((i + Y) mod m, (j + X) mod n). Chỉ cần giữ X mod n và Y mod m.

Hình chữ nhật được hỏi ứng với một vùng "quấn vòng" trên bảng gốc: theo mỗi chiều đoạn có thể bị cắt làm 2, nên tách thành tối đa 4 hình chữ nhật thường và tính bằng tổng tiền tố 2 chiều. O(mn + q).

Sub 1–2: dịch bảng thật và cộng trực tiếp.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau tung lenh(400x2)+lon
- Ghi chú: dich vong + tong tien to

## File

- `SOLPIN.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2019/Bai1_voi19_solpin 300
```
