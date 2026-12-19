# VOI 16 Bài 1 - SEQ198

Đề bài: [https://oj.vnoi.info/problem/seq198](https://oj.vnoi.info/problem/seq198) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Giữ lại nhiều phần tử nhất (đếm cả phần tử trùng giá trị, vì hiệu 0 không cấm). Viết x = 9·k + r với 0 ≤ r ≤ 8. Các cặp xung đột (hiệu 1, 8, 9): trong cùng khối k là r với r+1 và cặp (0, 8); giữa khối k và khối k+1 là cùng r (hiệu 9), r với r−1 ở khối sau (hiệu 8), và 8 với 0 ở khối sau (hiệu 1). Hai khối cách nhau ≥ 2 không xung đột.

Quy hoạch động lần lượt trên các khối có mặt, trạng thái là mặt nạ 9 bit các số dư được giữ; trọng số = số lần xuất hiện. Đáp án = m − giá trị lớn nhất.

Sub 1 (m ≤ 20): thử mọi tập con.

## Trạng thái

- Subtask có code: `sub1,sub2`
- Đã kiểm tra: mau+trau tap con(500x2)
- Ghi chú: DP khoi 9 mat na

## File

- `SEQ198.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2016/Bai1_seq198 300
```
