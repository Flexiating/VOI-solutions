# VOI 13 Bài 5 - Hành trình du lịch

Đề bài: [https://oj.vnoi.info/problem/tours13](https://oj.vnoi.info/problem/tours13) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Hành trình rẻ nhất qua i là một chu trình: đi từ i tới u bằng đường ngắn nhất rồi quay về bằng cạnh u → i. Vậy đáp án cho i = min(dist(i, u) + c(u, i)) trên mọi cạnh u → i, với dist tính bằng Dijkstra xuất phát từ i.

Chạy Dijkstra từ từng đỉnh: O(n·m log m). Cắt sớm: khi lấy ra đỉnh có khoảng cách ≥ chu trình tốt nhất đã thấy thì dừng. Đồ thị lưu dạng mảng liên tiếp (CSR) và đọc bằng fread để nhanh.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau Floyd(500)+n=1000 m=1e5
- Ghi chú: Dijkstra tu moi dinh + cat som

## File

- `TOURS13.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2013/Bai5_tours13 300
```
