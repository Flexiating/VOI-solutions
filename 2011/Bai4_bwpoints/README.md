# VOI 11 Bài 4 - Nối điểm đen trắng

Đề bài: [https://oj.vnoi.info/problem/bwpoints](https://oj.vnoi.info/problem/bwpoints) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sắp 2n điểm theo tọa độ. Mỗi đoạn nối điểm đen với điểm trắng luôn chứa một cặp điểm kề nhau (theo thứ tự đã sắp) khác màu, và có thể thay đoạn bằng cặp đó mà không đụng các đoạn khác. Vậy chỉ cần chọn nhiều nhất các cặp kề nhau khác màu không dùng chung điểm.

Tham lam từ trái sang: nếu điểm i và i+1 khác màu thì ghép và nhảy qua cả hai, ngược lại bỏ điểm i. O(n log n).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau DP(500)
- Ghi chú: tham lam cap ke nhau

## File

- `BWPOINTS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2011/Bai4_bwpoints 300
```
