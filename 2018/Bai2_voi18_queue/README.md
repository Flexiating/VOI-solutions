# VOI 18 Bài 2 - Dòng xe vào bến

Đề bài: [https://oj.vnoi.info/problem/voi18_queue](https://oj.vnoi.info/problem/voi18_queue) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Phục vụ được k xe đầu khi và chỉ khi k đoạn [a_i, b_i] đầu tiên ghép được với k điểm đỗ khác nhau. Nếu k xe ghép được thì mọi k' < k cũng được, nên chặt nhị phân k.

Kiểm tra một k: sắp các đoạn theo b tăng dần, mỗi đoạn lấy điểm trống nhỏ nhất ≥ a (DSU "điểm trống kế tiếp"); nếu điểm đó > b thì thất bại. Tham lam này đúng vì đoạn kết thúc sớm cần được ưu tiên. O(N log² N).

Sub 1–2: thử k tăng dần.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau Kuhn(500x2)+lon
- Ghi chú: chat nhi phan + tham lam

## File

- `QUEUE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2018/Bai2_voi18_queue 300
```
