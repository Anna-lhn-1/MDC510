#!/bin/bash

# 获取工程根目录（脚本所在位置）
ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
SRC_FILE="$ROOT_DIR/scp.sh"
TARGET_DIR="$ROOT_DIR/build/build-dp_gea/components"

PACK_SRC="$ROOT_DIR/pack_scripts"
PACK_DST="$ROOT_DIR/build/pack/packages"

echo "工程目录: $ROOT_DIR"
echo "源文件: $SRC_FILE"
echo "目标目录: $TARGET_DIR"
echo "pack_scripts 源目录: $PACK_SRC"
echo "pack/packages 目标目录: $PACK_DST"

# 检查源文件是否存在
if [ ! -f "$SRC_FILE" ]; then
    echo "❌ 错误：找不到 $SRC_FILE"
    exit 1
fi

# 检查目标目录是否存在
if [ ! -d "$TARGET_DIR" ]; then
    echo "❌ 错误：找不到目标目录 $TARGET_DIR"
    exit 1
fi

# 遍历 components 下的每一个子目录并复制 scp.sh
for dir in "$TARGET_DIR"/*; do
    if [ -d "$dir" ]; then
        cp "$SRC_FILE" "$dir/"
        echo "✅ 已复制 scp.sh 到 $dir"
    fi
done

# 额外：复制 pack_scripts 内容到 build/pack/packages/
if [ -d "$PACK_SRC" ]; then
    mkdir -p "$PACK_DST"
    cp -r "$PACK_SRC"/* "$PACK_DST"/
    echo "✅ 已复制 pack_scripts 内容到 $PACK_DST"
else
    echo "⚠️ 未找到 $PACK_SRC，跳过 pack_scripts 复制"
fi

