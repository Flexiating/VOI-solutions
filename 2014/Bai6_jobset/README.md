# VOI 14 Bài 6 - Chọn Công Việc

Đề bài: [https://oj.vnoi.info/problem/jobset](https://oj.vnoi.info/problem/jobset) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Đây là bài bao đóng có trọng số lớn nhất (maximum closure). Dựng mạng: nguồn → i với sức chứa p_i nếu p_i > 0; i → đích với sức chứa −p_i nếu p_i < 0; mỗi ràng buộc u → v là cạnh sức chứa vô cùng. Lát cắt hữu hạn ứng với một tập lựa chọn được, và đáp án = (tổng các p dương) − (luồng cực đại). Dùng Dinic; n ≤ 500, m ≤ 10^4 nên rất nhanh.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau bitmask(600)+lon
- Ghi chú: maximum closure / Dinic

## File

- `JOBSET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2014/Bai6_jobset 300
```
