# VOI 05 Bài 2 - Pháo hoa

Đề bài: [https://oj.vnoi.info/problem/qbfirewk](https://oj.vnoi.info/problem/qbfirewk) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Mã hoa là phép quay nhỏ nhất theo từ điển của một dãy vòng độ dài L = 2n (màu kề nhau lệch đúng 1). Vậy p = số lớp tương đương theo phép quay có đúng k cánh màu C. Đếm bằng bổ đề Burnside: p = (1/L)·Σ_{d | L} φ(L/d)·Fix(d), với Fix(d) = số dãy vòng độ dài d có đúng k/(L/d) cánh màu C, đếm bằng DP (vị trí, màu cuối, số cánh màu C), chốt màu đầu.

Số thứ tự của s = p − (số lớp mà mọi phép quay đều ≥ s theo từ điển) + 1. Điều kiện "mọi phép quay ≥ s" kiểm bằng automaton KMP trên s: trạng thái là tiền tố dài nhất của s đang khớp, gặp màu nhỏ hơn màu cần thì loại. Đếm lại theo Burnside với trạng thái automaton thêm vào DP (đoán trạng thái đầu = trạng thái cuối). Số rất lớn nên dùng __int128.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau liet ke(500)+n=30 m=32
- Ghi chú: Burnside + automaton KMP; __int128

## File

- `QBFIREWK.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2005/Bai2_qbfirewk 300
```
