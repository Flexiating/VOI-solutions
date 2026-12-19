# VOI 22 Bài 1 - Chọn cặp

Đề bài: [https://oj.vnoi.info/problem/voi22_pair](https://oj.vnoi.info/problem/voi22_pair) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Cố định tổng nhỏ nhất s; hai giá trị x, y ghép được khi x + y ∈ [s, s + d] (d ≤ 1). Mỗi giá trị x chỉ có tối đa hai bạn: s − x và s + 1 − x, nên đồ thị trên các giá trị là các đường đi (…, m+1, m−1, m+2, m−2, …); riêng giá trị m có 2m = s hoặc s + 1 ghép được với chính nó và luôn nằm ở đầu đường. Trên một đường đi có sức chứa cnt, ghép tham lam từ đầu lá (đầu không phải m) là tối ưu; tới m thì phần còn lại tự ghép từng đôi.

Mỗi cặp giá trị chỉ góp mặt ở tối đa 2 giá trị s, nên tổng số cạnh qua mọi s là O(n²). Sắp các cặp theo tổng rồi xử lý từng s. O(n² log n).

Sub 1: thử mọi cách ghép.

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau(500x2)+lon 0.75s
- Ghi chú: duong di + tham lam

## File

- `PAIR.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2022/Bai1_voi22_pair 300
```
