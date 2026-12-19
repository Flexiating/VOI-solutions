# VOI 07 Bài 3 - Robot cứu hỏa

Đề bài: [https://oj.vnoi.info/problem/qbrobot](https://oj.vnoi.info/problem/qbrobot) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Trước hết tính T* = thời gian nhỏ nhất từ 1 tới n bằng Dijkstra từ 1 và từ n. Chỉ giữ các cạnh nằm trên một đường đi nhanh nhất (d1[u] + t + dn[v] = T*); chúng tạo DAG theo d1 tăng dần, và mọi đường trong DAG đều là đường đơn.

Chặt nhị phân w. Với w cố định, duyệt DAG theo d1 tăng dần, tính best[v] = năng lượng còn lại lớn nhất khi tới v (tới trạm thì nạp đầy lại w). Còn nhiều năng lượng luôn tốt hơn, nên chỉ cần giữ giá trị lớn nhất. w hợp lệ nếu tới được n.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau liet ke duong(600)
- Ghi chú: DAG duong nhanh nhat + chat nhi phan w

## File

- `QBROBOT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2007/Bai3_qbrobot 300
```
