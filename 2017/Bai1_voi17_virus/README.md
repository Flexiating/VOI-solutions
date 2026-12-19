# VOI 17 Bài 1 - Virus

Đề bài: [https://oj.vnoi.info/problem/voi17_virus](https://oj.vnoi.info/problem/voi17_virus) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Đoạn [p, p+L−1] so với đoạn ngay sau nó [p+L, p+2L−1]: số vị trí khác nhau = số j trong cửa sổ độ dài L bắt đầu ở p có T[j] ≠ T[j+L].

Với mỗi độ dài L: lập mảng cộng dồn của [T[j] ≠ T[j+L]], lấy cửa sổ độ dài L có tổng nhỏ nhất → mn[L]. Mỗi truy vấn k: L lớn nhất có mn[L] ≤ k. O(m²) cho tất cả, mỗi truy vấn O(m).

Sub 1 (m ≤ 300): thử mọi đoạn O(m³).

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau moi doan(300x2)
- Ghi chú: cua so theo do lech

## File

- `VIRUS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2017/Bai1_voi17_virus 300
```
