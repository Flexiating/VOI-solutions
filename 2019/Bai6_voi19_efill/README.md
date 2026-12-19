# VOI 19 Bài 6 - Thiết kế đường điện

Đề bài: [https://oj.vnoi.info/problem/voi19_efill](https://oj.vnoi.info/problem/voi19_efill) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Hai phần độc lập.

Dây trên đa giác: xếp các đỉnh theo góc quanh trọng tâm (đa giác lồi), dây = chu vi − |ab| − cạnh dài nhất trong các cạnh còn lại.

Dây từ nguồn: cây Steiner nhỏ nhất nối a, b, c, d. Xét các ứng viên, mỗi ứng viên là độ dài của một cây có thật (nên không bao giờ nhỏ hơn đáp án): cây khung nhỏ nhất; điểm Fermat của 3 điểm cộng một cạnh tới điểm thứ tư; cây Steiner đầy đủ với 3 cách ghép cặp (p, q)(r, s). Cây đầy đủ dựng theo Melzak: E, F là đỉnh tam giác đều dựng trên pq và rs, điểm Steiner là giao của đường EF với đường tròn ngoại tiếp tam giác đều; thử cả 4 cách chọn phía. Cây tối ưu luôn thuộc một trong các dạng trên. Dùng long double, in 2 chữ số.

Sub 1 (thẳng hàng): đoạn nối hai điểm xa nhau nhất.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau tam phan 4 chieu(120x2)+hinh vuong lon
- Ghi chú: Melzak

## File

- `EFILL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2019/Bai6_voi19_efill 300
```
