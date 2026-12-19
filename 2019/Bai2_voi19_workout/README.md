# VOI 19 Bài 2 - Tập thể dục

Đề bài: [https://oj.vnoi.info/problem/voi19_workout](https://oj.vnoi.info/problem/voi19_workout) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dijkstra từ điểm đầu và điểm cuối của mọi người. Cạnh u→v "tốt" với người i nếu nó nằm trên một đường ngắn nhất của cả Nam lẫn người i, cùng chiều u→v.

Nhận xét: độ lệch giờ của người i tại u là d1(u) − dA_i(u). Hai cạnh tốt liên tiếp có cùng độ lệch, và các cạnh tốt cùng một độ lệch trên đường của Nam luôn là một đoạn liên tiếp, người i đi theo Nam được cả đoạn. Người khó tính chỉ dùng được độ lệch 0, nên mọi cạnh tốt có độ lệch 0 đều tính, không cần trạng thái.

Người dễ tính (≤ 5) mỗi người có 3 trạng thái: chưa đi cùng / đang đi cùng / đã tách. Quy hoạch động trên DAG đường ngắn nhất của Nam với 3^5 trạng thái; đang đi cùng thì đi tiếp khi cạnh còn tốt (luôn không thiệt), người chưa đi có thể bắt đầu ở bất kỳ cạnh tốt nào. Cạnh được cộng nếu có ít nhất một người đi cùng.

## Trạng thái

- Subtask có code: `sub5`
- Đã kiểm tra: mau+trau moi duong/gio(500)+lon
- Ghi chú: DP 3^5 tren DAG

## File

- `WORKOUT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2019/Bai2_voi19_workout 300
```
