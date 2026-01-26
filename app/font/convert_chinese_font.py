import re
import sys

def convert_font_data(input_file, output_file):
    """
    将字体数据文本文件转换为C语言结构体数组格式
    兼容中文字符(16x16=128字节)和英文字符(8x16=32字节/8x8=16字节)
    输出文件编码为ANSI(GBK/GB2312)，适配Keil/STM32开发环境
    """
    # 读取文件内容（保留行结构，便于按字符块处理）
    # 读取时自动识别编码，优先UTF-8，兼容ANSI
    try:
        with open(input_file, 'r', encoding='utf-8') as f:
            lines = [line.strip() for line in f.readlines() if line.strip()]
    except UnicodeDecodeError:
        with open(input_file, 'r', encoding='gbk') as f:
            lines = [line.strip() for line in f.readlines() if line.strip()]
    
    # 存储所有字符的完整数据
    char_data_list = []
    
    # 临时存储当前字符的点阵数据和注释
    current_hex = []
    current_comment = None
    
    # 逐行解析（按字符块分割，而非全局分割）
    for line in lines:
        # 匹配0x开头的十六进制数值
        hex_values = re.findall(r'0x[0-9A-Fa-f]{2}', line)
        current_hex.extend(hex_values)
        
        # 匹配注释行 /*"字符",序号*/
        comment_match = re.search(r'/\*"([^"]+)",(\d+)\*/', line)
        if comment_match:
            char_name = comment_match.group(1)
            char_num = comment_match.group(2)
            current_comment = (char_name, char_num)
            
            # 根据字符类型自动判断长度
            char_length = 0
            if len(char_name) == 1:
                # 区分中英文：中文字符长度=1但编码范围不同
                if '\u4e00' <= char_name <= '\u9fff':  # 中文汉字
                    char_length = 128
                else:  # 英文字母/数字/符号
                    # 自动适配常见英文长度：优先32字节(8x16)，其次16字节(8x8)
                    if len(current_hex) >= 32:
                        char_length = 32
                    elif len(current_hex) >= 16:
                        char_length = 16
                    else:
                        char_length = len(current_hex)  # 兼容自定义长度
            else:
                char_length = 128  # 默认中文长度
            
            # 截取当前字符的点阵数据（防止多取/少取）
            char_hex = current_hex[:char_length]
            # 补充0x00到指定长度（防止数据不足）
            if len(char_hex) < char_length:
                char_hex += ['0x00'] * (char_length - len(char_hex))
            
            # 存储当前字符数据
            char_data_list.append({
                'hex': char_hex,
                'name': char_name,
                'num': char_num
            })
            
            # 重置临时变量
            current_hex = current_hex[char_length:]  # 剩余数据留给下一个字符
            current_comment = None
    
    # 处理最后一行没有注释的剩余数据
    if current_hex and len(current_hex) > 0:
        char_data_list.append({
            'hex': current_hex,
            'name': f'unknown_{len(char_data_list)}',
            'num': str(len(char_data_list))
        })
    
    # 生成C代码
    c_code = []
    c_code.append('static const font_chinese_t chinese_font[] = ')
    c_code.append('{')
    
    # 为每个字符生成结构体（兼容任意长度）
    for idx, char_data in enumerate(char_data_list):
        char_hex = char_data['hex']
        char_name = char_data['name']
        char_num = char_data['num']
        
        # 生成点阵数据行（每行16个数值，保持格式美观）
        model_lines = []
        for i in range(0, len(char_hex), 16):
            line_hex = char_hex[i:i+16]
            line_str = ', '.join(line_hex) + ','
            model_lines.append(f'            {line_str}')
        
        # 拼接当前字符的结构体
        char_struct = f'''    {{
        .name = "{char_name}",
        .model = (const uint8_t[]) {{
{chr(10).join(model_lines)}
            /*"{char_name}",{char_num}*/
        }},
    }},'''
        c_code.append(char_struct)
    
    # 添加空结构体作为结束标记
    c_code.append('    {}')
    c_code.append('};')
    
    # 添加必要的类型定义
    header_code = '''#include <stdint.h>

// 通用字体结构体定义（兼容中英文）
typedef struct {
    const char* name;           // 字符名称
    const uint8_t* model;       // 点阵数据
} font_chinese_t;

'''
    
    # 合并所有代码
    final_code = header_code + '\n'.join(c_code)
    
    # 写入输出文件 - 核心修改：指定编码为ANSI(gbk)
    # windows下的ANSI对应gbk，linux/mac下对应utf-8，这里适配windows开发环境
    if sys.platform == 'win32':
        with open(output_file, 'w', encoding='gbk', errors='replace') as f:
            f.write(final_code)
    else:
        with open(output_file, 'w', encoding='utf-8') as f:
            f.write(final_code)
    
    print(f"转换完成！")
    print(f"处理了 {len(char_data_list)} 个字符（含中文{sum(1 for d in char_data_list if len(d['hex'])==128)}个，英文/其他{sum(1 for d in char_data_list if len(d['hex'])!=128)}个）")
    print(f"输出文件编码: {'ANSI(GBK)' if sys.platform == 'win32' else 'UTF-8'}")
    print(f"输出文件: {output_file}")

def main():
    # 配置输入输出文件路径（使用原始字符串避免转义）
    input_file = r'D:\lenovo\Desktop\STM32F4_Template\app\font\font_data.txt'
    output_file = r'D:\lenovo\Desktop\STM32F4_Template\app\font\chinese_font.c'
    
    # 执行转换
    convert_font_data(input_file, output_file)

if __name__ == "__main__":
    main()