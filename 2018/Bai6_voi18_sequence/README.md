# VOI 18 Bài 6 - Dãy xấp xỉ tăng

Đề bài: [https://oj.vnoi.info/problem/voi18_sequence](https://oj.vnoi.info/problem/voi18_sequence) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Đặt c_i = a_i − i và d_i = b_i − i: B tăng chặt ⇔ D không giảm, và |a_i − b_i| = |c_i − d_i|. Bài toán thành hồi quy đơn điệu theo chuẩn L1.

Slope trick: dùng hàng đợi ưu tiên max. Với mỗi c_i: đẩy c_i vào; nếu đỉnh > c_i thì cộng (đỉnh − c_i) vào đáp án, lấy đỉnh ra và đẩy c_i thêm lần nữa. Gọi opt_i là đỉnh sau bước i. Truy vết ngược: d_N = opt_N, d_i = min(opt_i, d_{i+1}); in b_i = d_i + i. O(N log N).

Sub 2–4 (N ≤ 3000): quy hoạch động f[i][j] trên các giá trị c đã nén (giá trị tối ưu luôn nằm trong tập c), lấy min tiền tố.

## Trạng thái

- Subtask có code: `sub4,sub5`
- Đã kiểm tra: mau+trau DP gia tri(500x2)+checker
- Ghi chú: slope trick

## File

- `SEQUENCE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2018/Bai6_voi18_sequence 300
```
