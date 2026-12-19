# VOI 26 Bài 6 - Cắm trại

Đề bài: [https://oj.vnoi.info/problem/voi26_camp](https://oj.vnoi.info/problem/voi26_camp) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Bài cây Steiner Euclid, chấm theo độ dài. Với K ≤ 10 điểm trên đường tròn (vị trí lồi): với mọi tập con T, thử mọi cây Steiner đầy đủ phẳng (lá theo thứ tự trên đường tròn, có Catalan(|T| − 2) cấu trúc), tối ưu vị trí điểm Steiner bằng lặp Weiszfeld (mỗi điểm về điểm Fermat của 3 láng giềng). Sau đó DP trên tập con ghép các thành phần đầy đủ thành cây: f(S) = min f((S \ T) ∪ {v}) + full(T). Đạt đủ điểm cả 5 subtask có số liệu trong đề; có checker.cpp để tính độ dài.

## Trạng thái

- Subtask có code: `full`
- Đã kiểm tra: mau + 5 subtask co A: du diem
- Ghi chú: Steiner, checker

## File

- `CAMP.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2026/Bai6_voi26_camp 300
```
