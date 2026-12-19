# VOI 15 Bài 5 - Chia phần

Đề bài: [https://oj.vnoi.info/problem/vodivide](https://oj.vnoi.info/problem/vodivide) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sơn luôn nhận đồng có a nhỏ hơn trong cặp. Một tập S gồm N/2 đồng của Sơn làm được khi mỗi đồng trong S ghép được với một đồng ngoài S có a lớn hơn. Theo định lý Hall, sau khi sắp các đồng theo a giảm dần, điều đó tương đương: mọi tiền tố độ dài i chứa không quá ⌊i/2⌋ đồng của S.

Tham lam: duyet theo a giảm dần, đưa b vào heap min, và giữ heap không quá ⌊i/2⌋ phần tử (bỏ b nhỏ nhất). Cuối cùng heap là tập S có tổng b lớn nhất. Dựng cặp bằng ngăn xếp: gặp đồng ngoài S thì đẩy vào, gặp đồng của S thì ghép với đồng trên đỉnh. O(N log N).

Giả định khi hai đồng bằng a: Sơn lấy được đồng mình muốn (đề không nói rõ).

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau DP(600)+checker
- Ghi chú: Hall + heap; bang a coi Son duoc chon

## File

- `VODIVIDE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2015/Bai5_vodivide 300
```
