# VOI 17 Bài 4 - Tàu điện ngầm

Đề bài: [https://oj.vnoi.info/problem/voi17_metro](https://oj.vnoi.info/problem/voi17_metro) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Chi phí chuyển tuyến F(i, j) = i·δ + j tách được thành hai phần: i·δ trả khi đến một ga bằng tuyến i (nếu còn đi tiếp), j trả khi rời ga bằng tuyến j (nếu không phải lần đi đầu tiên). Vì vậy chỉ cần Dijkstra trên đỉnh với trạng thái "đang ở ga x, sẵn sàng đi tiếp" (đã trả phần đến), cộng thêm hai trạng thái riêng: "xuất phát ở u" (đi tuyến đầu không trả j) và "đã đến v" (tuyến cuối không trả i·δ).

Đi tuyến j từ x sẵn sàng: tới trạng thái sẵn sàng ở đích tốn j + t_j + j·δ; nếu đích là v thì tới trạng thái kết thúc tốn j + t_j. O((n + m) log).

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau Bellman-Ford trang thai canh(500)
- Ghi chú: Dijkstra chi phi tach

## File

- `METRO.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2017/Bai4_voi17_metro 300
```
