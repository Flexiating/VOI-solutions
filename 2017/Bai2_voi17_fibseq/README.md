# VOI 17 Bài 2 - Dãy Fibonacci

Đề bài: [https://oj.vnoi.info/problem/voi17_fibseq](https://oj.vnoi.info/problem/voi17_fibseq) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Luôn có đáp án vì k ≤ n. Xét k số đầu F_i, …, F_{i+k−1} và k+1 tổng tiền tố P_0 = 0, P_1, …, P_k theo mod k: theo nguyên lý Dirichlet có hai tổng bằng nhau P_l ≡ P_j, nên đoạn F_{i+l}, …, F_{i+j−1} có tổng chia hết cho k.

Chỉ cần F_i và F_{i+1} mod k: lặp khi i ≤ 1e6, còn i ≤ 1e15 thì dùng nhân đôi nhanh (fast doubling) / nhân ma trận. Sau đó đi tiếp và lưu vị trí đầu tiên của mỗi số dư. O(k + log i).

Sub i ≤ 1e6: lặp từ đầu.

## Trạng thái

- Subtask có code: `sub3,sub6`
- Đã kiểm tra: mau+trau tap con(400x2)+checker
- Ghi chú: Dirichlet tong tien to

## File

- `FIBSEQ.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2017/Bai2_voi17_fibseq 300
```
