# VOI 24 Bài 5 - Mạng truyền tin

Đề bài: [https://oj.vnoi.info/problem/voi24_netw](https://oj.vnoi.info/problem/voi24_netw) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dựng cây Kruskal bằng cách thêm cạnh theo giới hạn giảm dần. Khi cạnh (a, b, w) nối thành phần A (chứa a) với B (chứa b), mọi cặp r ∈ A, x ∈ B có Cmin = w và D(r, x) = d(r, a) + 1 + d(b, x). Vậy mỗi r ∈ A được cộng w·[|B|·(d+1)² + 2(d+1)·S1 + S2] với d = d(r, a), S1 = Σ_{x∈B} d(b, x), S2 = Σ d(b, x)²: một đa thức bậc 2 theo khoảng cách tới a (tương tự cho r ∈ B).

Duyệt cây Kruskal: khi vào nhánh A thì "bật" điểm a với hệ số, ra thì tắt; tại lá r hỏi Σ α·d(r, a)² + β·d(r, a) bằng centroid decomposition (mỗi centroid giữ Σα, Σα·d, Σα·d², Σβ, Σβ·d). S1, S2 của một thành phần: lá của một nút cây Kruskal là một đoạn liên tiếp trong thứ tự lá, nên quét offline thêm từng điểm rồi lấy hiệu hai tiền tố.

- Sub 1: BFS từ mỗi đỉnh, O(N²).

- Sub 2–6: cách trên, O(N log² N).

## Trạng thái

- Subtask có code: `sub1,sub6`
- Đã kiểm tra: mau+trau(400x2)+lon 0.18s
- Ghi chú: KRT + centroid

## File

- `NETW.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2024/Bai5_voi24_netw 300
```
