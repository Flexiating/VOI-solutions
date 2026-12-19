# Sinh README.md cho từng bài và README.md chính từ tools/problems.json, tools/guides.jsonl, tools/status.tsv.
#   python3 -I tools/gen_readme.py   (chạy ở thư mục gốc repo)
import json, glob, os, collections
root = os.getcwd()
probs = {p['code']: p for p in json.load(open('tools/problems.json'))}
guides = {}
for line in open('tools/guides.jsonl'):
    g = json.loads(line); guides[g['code']] = g
status = {}
rows = open('tools/status.tsv').read().splitlines()
head = rows[0].split('\t')
for r in rows[1:]:
    c = r.split('\t'); status[c[0]] = dict(zip(head, c + [''] * (len(head) - len(c))))
dirs = {}
for p in sorted(glob.glob('20*/Bai*')):
    code = os.path.basename(p).split('_', 1)[1]; dirs[code] = p
assert set(dirs) == set(probs) == set(guides) == set(status), 'thiếu dữ liệu'

def files_of(p):
    return sorted(os.listdir(p))

for code, p in dirs.items():
    pr, g, st = probs[code], guides[code], status[code]
    main = [f for f in files_of(p) if f.endswith('.cpp') and f not in ('trau.cpp', 'sinh.cpp', 'checker.cpp')][0]
    lines = [f"# {pr['title']}", '',
             f"Đề bài: [{pr['url']}]({pr['url']}) (đề không được chép vào repo này).", '',
             '> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.', '',
             '## Hướng dẫn', '', g['guide'].replace('\n', '\n\n'), '',
             '## Trạng thái', '',
             f"- Subtask có code: `{st['subs']}`",
             f"- Đã kiểm tra: {st['kiem_tra']}"]
    if st.get('ghi_chu'): lines.append(f"- Ghi chú: {st['ghi_chu']}")
    lines += ['', '## File', '', f"- `{main}`: lời giải, mỗi subtask một `namespace subX`."]
    if os.path.exists(f'{p}/trau.cpp'): lines.append('- `trau.cpp`: lời giải trâu để đối chiếu.')
    if os.path.exists(f'{p}/sinh.cpp'): lines.append('- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).')
    if os.path.exists(f'{p}/checker.cpp'): lines.append('- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.')
    lines += ['', '```bash', f'tools/stress.sh {p} 300', '```', '']
    open(f'{p}/README.md', 'w').write('\n'.join(lines))

by_year = collections.defaultdict(list)
for code, p in dirs.items(): by_year[probs[code]['year']].append((p, code))
L = ['# VOI-solutions', '',
     f'Lời giải {len(dirs)} bài thi chọn học sinh giỏi Quốc gia môn Tin học (VOI) từ 2005 đến 2026, viết bằng C++17.', '',
     '> **Lưu ý.** Lời giải và hướng dẫn do AI (Claude) viết theo template và cách code của tác giả repo. '
     'Chưa bài nào được nộp thử trên VNOJ. Mỗi bài chỉ được đối chiếu với lời giải trâu trên test ngẫu nhiên nhỏ '
     'và chạy thử trên test lớn tự sinh. Khi đề chưa rõ, lời giải ghi rõ giả định ở cột Ghi chú. Hãy nộp thử trước khi tin.', '',
     '## Cấu trúc', '',
     '- `<năm>/Bai<k>_<mã>/`: một bài. Gồm lời giải `<MÃ>.cpp`, `trau.cpp`, `sinh.cpp`, có thể có `checker.cpp`, và `README.md` hướng dẫn.',
     '- Lời giải chia `namespace sub1`, `sub2`, … theo subtask; `main` chọn subtask theo giới hạn.',
     '- Đề bài không có trong repo. Mỗi bài có link tới VNOJ.', '',
     '## Đối chiếu với trâu', '',
     '```bash',
     'tools/stress.sh 2026/Bai1_voi26_light 300        # tự chọn subtask theo test',
     'tools/stress.sh 2026/Bai1_voi26_light 300 sub1   # ép chạy một subtask (biên dịch với -DFORCE=sub1)',
     '```', '',
     'Mặc định dùng `g++-16`; đổi bằng biến `CXX`, ví dụ `CXX=g++ tools/stress.sh ...`.', '',
     '## Danh sách bài', '']
for y in sorted(by_year, reverse=True):
    L += [f'### {y}', '', '| Bài | Lời giải | Subtask | Đã kiểm tra | Ghi chú |', '|---|---|---|---|---|']
    for p, code in sorted(by_year[y]):
        pr, st = probs[code], status[code]
        name = pr['title'].split(' - ', 1)[-1]
        L.append(f"| [{pr['label']} – {name}]({pr['url']}) | [{os.path.basename(p)}]({p}) | `{st['subs']}` | {st['kiem_tra']} | {st.get('ghi_chu','')} |")
    L.append('')
L += ['## Nguồn', '',
      '- Đề bài: kỳ thi VOI của Bộ Giáo dục và Đào tạo; bản đề trực tuyến trên [VNOJ](https://oj.vnoi.info).',
      '- Thư mục `tools/`: script đối chiếu, template, dữ liệu sinh README (`gen_readme.py`).', '']
open('README.md', 'w').write('\n'.join(L))
print('ok', len(dirs))
