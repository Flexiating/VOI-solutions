# VOI 11 Bài 6 - Nâng cấp mạng

Đề bài: [https://oj.vnoi.info/problem/upgranet](https://oj.vnoi.info/problem/upgranet) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Thông lượng lớn nhất giữa hai máy bằng giá trị nhỏ nhất trên đường đi giữa chúng trong cây khung LỚN nhất (Kruskal theo trọng số giảm dần).

Cạnh thuộc cây đã đạt yêu cầu. Cạnh ngoài cây (u, v, w) có w không vượt min trên đường cây u–v, và phải nâng lên đúng giá trị đó; việc nâng không làm thay đổi thông lượng lớn nhất của cặp nào khác. Đáp án = tổng (min đường − w) trên các cạnh ngoài cây; tính min đường bằng LCA nhảy nhị phân. O((n + m) log n).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau Floyd max-min(500)
- Ghi chú: cay khung lon nhat + LCA min

## File

- `UPGRANET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2011/Bai6_upgranet 300
```
