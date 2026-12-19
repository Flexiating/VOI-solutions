# VOI 26 Bài 2 - Quà Noel

Đề bài: [https://oj.vnoi.info/problem/voi26_gift](https://oj.vnoi.info/problem/voi26_gift) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Chọn T túi, mỗi túi K món khác loại tương đương chọn c_i món loại i với c_i ≤ min(S_i, T) và tổng c_i = T·K (xếp vòng tròn vào T túi). Vậy chi phí nhỏ nhất là lấy T·K món rẻ nhất, mỗi loại tối đa min(S_i, T) món. Bỏ một túi thì chi phí giảm, nên chi phí tăng theo T và loại 2 chặt nhị phân T.

- Sub 1 (S_i = 1): tổng tiền tố của các món rẻ nhất.

- Sub 2, 3: tính chi phí trực tiếp O(N) trên mảng đã sắp xếp.

- Sub 4, 5: cây phân đoạn bền vững theo T; loại có S_i < T lấy hết S_i món, loại còn lại lấy T món. Đi xuống cây để lấy đúng T·K món rẻ nhất trong O(log N).

## Trạng thái

- Subtask có code: `sub1,sub3,sub5`
- Đã kiểm tra: mau+trau(300x3)
- Ghi chú: persistent seg theo T

## File

- `GIFT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2026/Bai2_voi26_gift 300
```
