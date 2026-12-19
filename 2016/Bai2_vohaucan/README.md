# VOI 16 Bài 2 - Hậu cần

Đề bài: [https://oj.vnoi.info/problem/vohaucan](https://oj.vnoi.info/problem/vohaucan) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Bài toán "xe chở xăng qua sa mạc". Chuyển toàn bộ xăng lần lượt qua từng đoạn giữa hai bể liên tiếp (độ dài d = D, đoạn cuối có thể ngắn hơn); lượng xăng ở mỗi bể càng nhiều càng tốt vì hàm chuyển là đơn điệu.

Với X lít ở đầu đoạn và n chuyến đi tới (n − 1 chuyến quay về): chở được tối đa min(X, nK), tốn (2n − 1)·d, nên g(X) = max_n [min(X, nK) − (2n − 1)d]. Nếu K ≤ 2d thì chỉ đi một chuyến: min(X, K) − d. Nếu K > 2d, với q = X div K, r = X mod K: chọn n = q + 1 (được X − (2q+1)d) khi r ≥ 2d, ngược lại n = q (được qK − (2q−1)d). Không đi được (X < d hoặc K < d) thì in −1.

Số đoạn tới 1e9: gộp các bước liên tiếp có cùng q (mỗi bước X giảm đúng (2q+1)d) thành một phép tính; mỗi lần đổi q thì q giảm theo tỉ lệ (1 − 2d/K), nên số vòng lặp nhỏ.

Sub 1 (L/D ≤ 1e4): tính từng đoạn.

## Trạng thái

- Subtask có code: `sub1,sub2`
- Đã kiểm tra: mau+trau thu moi n(600x2)+doi chieu sub1/sub2 400 test lon
- Ghi chú: jeep + gop buoc

## File

- `VOHAUCAN.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2016/Bai2_vohaucan 300
```
