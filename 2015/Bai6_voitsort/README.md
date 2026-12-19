# VOI 15 Bài 6 - Cây hoán vị

Đề bài: [https://oj.vnoi.info/problem/voitsort](https://oj.vnoi.info/problem/voitsort) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Thứ tự sau của cây Cartesian (gốc là max) chính là kết quả sắp xếp bằng một ngăn xếp: đẩy lần lượt, trước khi đẩy x thì lấy ra mọi phần tử nhỏ hơn x. Vì vậy hoán vị có tính chất TSort ⇔ sắp được bằng một ngăn xếp ⇔ không chứa mẫu 231.

Đáp án = (số hoán vị TSort ≤ hoán vị cuối) − (số < π). Hoán vị cuối tìm bằng next_permutation k − 1 lần (chi phí trung bình O(1) mỗi lần).

Đếm số hoán vị TSort nhỏ hơn σ: duyệt tiền tố, giữ trạng thái ngăn xếp. Số cách hoàn thành = tích Catalan(số giá trị chưa dùng trong mỗi khe giữa các phần tử ngăn xếp). Phần tử kế tiếp chỉ có thể nằm trong khe chứa giá trị chưa dùng nhỏ nhất; nếu chọn giá trị có thứ hạng a trong khe G phần tử thì khe đó tách thành Catalan(a)·Catalan(G−1−a). O(n²).

Các số Catalan rất lớn nhưng đáp án ≤ k, nên tính theo mod 2^64 (unsigned tràn số) vẫn ra hiệu đúng.

Sub 1: duyệt từng hoán vị và kiểm tra bằng ngăn xếp.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau(500x3)+n=1000 k=1e6
- Ghi chú: 231-avoiding, dem tien to Catalan mod 2^64

## File

- `VOITSORT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2015/Bai6_voitsort 300
```
