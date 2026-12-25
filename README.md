# TinySimulator

C++ で、シミュレーターの土台を小さく作る学習用リポジトリ。描画、シーンと時間、陰影と影、レイと BVH、物理、センサー（LiDAR）を順に作る。段階と日程は [docs/plan.md](docs/plan.md) に書く。

- 今できること: 3D の三角形を透視投影し、PPM 画像に描く（段階1〜6）。
- 作らないもの: 音、UI、エディタ、スクリプト、外部とのデータのやりとり（ROS 2 など）。

## 開発環境

- エディタは VS Code を使う。
- 拡張機能「C/C++」（発行元: Microsoft、ID: `ms-vscode.cpptools`）を入れる。入力の予測と、`Shift` + `Alt` + `F` でのコードの整形に使う。

## 座標系

Unity と同じ決まりにする。

- **左手系**: X = 右、Y = 上、Z = 奥（画面の向こう）。
- **列ベクトル**: ベクトルは縦に並べ、行列は左から掛ける（`M * v`）。
  - 変換を続けるときは、右から順に効く（`P * V * M * v` なら M → V → P の順）。

## ビルドとテスト

プロジェクトのフォルダで、次の順に実行する。

```powershell
# 準備: CMakeLists.txt を読み、build フォルダにビルド用のファイルを作る
cmake -S . -B build

# ビルド: .cpp から .exe を作る
cmake --build build

# テスト: 登録したテストを動かし、成功か失敗かを表示する
ctest --test-dir build -C Debug
```

## 実行方法

ビルドした後、プロジェクトのフォルダで次を実行する。

```powershell
# 実行: 3D の三角形を描き、実行したフォルダに triangle.ppm を保存する
.\build\Debug\rasterizer.exe

# 実行: 親子の立方体が動く連続画像を描き、実行したフォルダに frame_000.ppm〜frame_059.ppm を保存する
.\build\Debug\animation.exe

# 変換: README に載せるため、PPM を PNG に変える（Python と Pillow を使う）
python -c "from PIL import Image; Image.open('triangle.ppm').save('docs/images/triangle.png')"
```

## 出力画像

z = -3 のカメラから、原点にある 3D の三角形を透視投影し、赤で塗りつぶした結果（200×200、PNG に変換して掲載）。

![投影した三角形](docs/images/triangle.png)
