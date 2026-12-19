# VOI 13 Bài 3 - Mạng truyền thông

Đề bài: [https://oj.vnoi.info/problem/comnet](https://oj.vnoi.info/problem/comnet) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Cạnh k = (u, v, w) nằm trong ít nhất một cây khung nhỏ nhất khi và chỉ khi u và v KHÔNG liên thông bằng các cạnh có trọng số nhỏ hơn hẳn w. Một cạnh không nằm trong cây khung nhỏ nhất nào thì cũng không phải cầu (cầu có mặt trong mọi cây khung). Vì vậy đáp án là YES khi và chỉ khi u, v liên thông bằng các cạnh khác có trọng số < w_k.

Mỗi giả định là độc lập: áp chi phí mới, dựng DSU chỉ với các cạnh nhẹ hơn, trả lời, rồi khôi phục chi phí cũ. O(M·α) cho mỗi truy vấn, Q ≤ 30. Dữ liệu tới 10^6 cạnh nên đọc bằng fread.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau liet ke cay khung(500)+M=1e6 Q=30 0.18s
- Ghi chú: DSU canh nhe hon; gia dinh doc lap

## File

- `COMNET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2013/Bai3_comnet 300
```
