# VOI 16 Bài 6 - Đốn Cây

Đề bài: [https://oj.vnoi.info/problem/vodoncay](https://oj.vnoi.info/problem/vodoncay) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tính tầm đổ theo hiệu ứng domino: L[i] là cây trái nhất bị đổ khi cây i đổ sang trái, R[i] tương tự sang phải. Dùng ngăn xếp: khi xét i, nuốt các cây trên ngăn xếp nằm trong tầm trực tiếp của i và mở rộng tầm bằng tầm của chúng. O(n).

Chia hàng cây thành các khối liên tiếp, mỗi khối do một cây làm đổ: đổ trái từ đầu phải [a, i] cần a ≥ L[i]; đổ phải từ đầu trái [j, i] cần R[j] ≥ i. dp[i] = số cây ít nhất để đổ hết 1..i. Phần đổ trái là min dp trên đoạn [L[i]−1, i−1] (ngăn xếp min hậu tố + chặt nhị phân); các đoạn [j, R[j]] lồng nhau nên phần đổ phải dùng ngăn xếp giữ min dp[j−1].

Thứ tự cưa: các cây đổ phải từ phải sang trái, rồi các cây đổ trái từ trái sang phải. Trong lời giải tối ưu không cây được chọn nào nằm trong tầm đổ của cây khác (nếu có thì gộp được, bớt một cây), nên thứ tự này không bị chặn.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau BFS bitmask(600)+checker mo phong+n=4e6
- Ghi chú: domino + DP + thu tu cua

## File

- `VODONCAY.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2016/Bai6_vodoncay 300
```
