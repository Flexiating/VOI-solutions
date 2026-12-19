# VOI 16 Bài 4 - Trại bò tót

Đề bài: [https://oj.vnoi.info/problem/rbull](https://oj.vnoi.info/problem/rbull) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Với mỗi tâm, bán kính hợp lệ có tính đơn điệu (hình thoi lớn chứa hình thoi nhỏ), nên chỉ cần bán kính lớn nhất hợp lệ.

Hai cọc kề nhau p, q đều nằm trong hình thoi tâm c bán kính r khi và chỉ khi khoảng cách L1 từ c tới trung điểm của pq ≤ r − 0.5. Trên lưới nhân đôi toạ độ, BFS đa nguồn từ trung điểm của mọi cặp cọc kề nhau cho khoảng cách dist tới mỗi ô; bán kính xung đột R = (dist + 1)/2, nên bán kính tối đa là R − 1, lấy min với giới hạn biên.

Đếm cọc trong hình thoi: đổi sang toạ độ xoay u = x + y, v = x − y thì hình thoi thành hình vuông, dùng mảng cộng dồn 2 chiều. O(mn).

Sub 1: thử từng bán kính tăng dần.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau moi tam/ban kinh(500x2)+checker+lon
- Ghi chú: BFS trung diem + toa do xoay

## File

- `RBULL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2016/Bai4_rbull 300
```
