# VOI 05 Bài 1 - Phân đoạn

Đề bài: [https://oj.vnoi.info/problem/qbsegpar](https://oj.vnoi.info/problem/qbsegpar) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Chặt nhị phân M. Với M cố định, đoạn (j, i] hợp lệ khi S[i] − S[j] ≤ M, tức S[j] ≥ S[i] − M (S là tổng tiền tố). Tính lo[i] và hi[i] = số đoạn ít nhất và nhiều nhất để chia a[1..i] với mọi đoạn có tổng ≤ M; lấy min/max trên các j có S[j] ≥ S[i] − M bằng cây Fenwick theo thứ tự nén của S.

Vì có số âm nên không tham lam được, nhưng các số đoạn khả thi tạo thành một khoảng liên tục, nên M đạt khi lo[n] ≤ k ≤ hi[n]. O(n log n log C).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(800)+n=15000 0.06s
- Ghi chú: chat nhi phan + min/max so doan bang Fenwick

## File

- `QBSEGPAR.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2005/Bai1_qbsegpar 300
```
