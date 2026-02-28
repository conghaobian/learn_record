#include <stdio.h>
#include <stdint.h>

// 参考连接
// https://zhuanlan.zhihu.com/p/674906821

// IEEE-754规定用以下形式表示一个浮点数
// V = (-1)^s * M * 2^E
// s 符号位（Sign bit）：表示数值的正负
// M 尾数（Mantissa）：表示数值的有效数字
// E 指数（Exponent）：决定小数点的位置


// float数据格式：
// sign     exp     frac
// 1        8       23

// 浮点数分类
//                              exp                 frac
// 规格化的                      不全为0且不全为1     任意值
// 非规格化的                    全为0               任意值
// 特殊的   
//    Inf(无穷大)                每一位都为1          每一位都为0
//    Nan(Not a Num)            每一位都为1          !每一位都为0


void inf_test()
{
    // 无穷大
    int32_t test = 0b01111111100000000000000000000000;

    float fp = *((float*)(&test)); 

    printf("fp [%f]\n", fp); //fp [inf]
}


void nan_test()
{
    // 非数
    int32_t test = 0b01111111100000000000000000000001;

    float fp = *((float*)(&test)); 

    printf("fp [%f]\n", fp); //fp [nan]
}

void normalize_test()
{
    // 规格化
    // V = (-1)^s * M * 2^E = (-1)^s * 1.fac * 2^(exp - bias)
    // E = exp - bias;  exp = E + bias;
    //      bias是一个预设的偏移量, bias = 2^(k-1) -1, 其中k为exp的位数
    //          以fp32为例: exp位数为8, 则bias = 2^(8 - 1) - 1 = 2^7 - 1 = 127
    //      bias的目的：当指数E为负数时, 通过偏移, 转为正数, 即保证exp为正数, 从而简化处理
    //          以fp32为例, exp位数为8, 范围是[0, 255], bias为127, 则E的范围是[-127, 128]
    //          当exp为全0, 即E = -127, 表示非规格数
    //          当exp为全1, 即E = 128, 表示特殊数
    // M = 1 + frac
    //      frac的范围是[0, 1)
    //      为确保浮点数的唯一性， IEEE-754规定规格化浮点数最高位一定是非零的
    //      frac的最高位总是1, 就没必要存储了, 还可以使尾数部分中多一位的存储空间, 提高精度
    
    // 浮点数的十进制1.0如何表示：
    // sign = 0, 正数
    // M = 1, 即frac = 0 = 0b0.0
    // E = 0, 即exp = 127 = 0b01111111
    int32_t test = 0b00111111100000000000000000000000;

    float fp = *((float*)(&test)); 

    printf("fp [%f]\n", fp); // fp [1.000000]

    // 浮点数的十进制1.125如何表示：
    // sign = 0, 正数
    // M = 1.125, 即frac = 0.125= 0b0.001
    // E = 0, 即exp = 127 = 0b01111111
    int32_t test1 = 0b00111111100100000000000000000000;

    float fp1 = *((float*)(&test1)); 

    printf("fp1 [%f]\n", fp1); // fp1 [1.125000]

}

void denormalize_test()
{
    // 非规格化
    // 因为规格化数中M >= 1, 以fp32为例, 规格化数可以表示的最小正数为2^(1 - 127) = 2^(-126), 故需要非规格化数表示[0, 2^(-126))的正数; 负数同理
    // V = (-1)^s * M * 2^E = (-1)^s * 0.frac * 2^(1 - bias)
    // E = 1 - bias
    //      因为规格化数表示的最小数为2^(1 - bias), 为了平滑过渡, 故非规格数的指数需要设定为1 - bias
    // M = frac
    //      不包含隐含的 1 使得非规格化数能够在浮点数表示中填补 0 和最小规格化数之间的空隙，提供对极小数值的连续表示
    //      避免下溢: M以0开始, 使得非规格化数可以表示比2^(1 - bias)还小的数， 避免数据下溢到0
    //      精度牺牲：frac的有效位对比规格化数少一位

    // 浮点数的十进制0.0如何表示：
    // sign = 0, 正数
    // M = 0.0, 即frac = 0.0= 0b0.0
    // E = 1 - 127 = -126, 与exp无关; 非规格化中定义exp=0
    int32_t test = 0b00000000000000000000000000000000;

    float fp = *((float*)(&test)); 

    printf("fp [%f]\n", fp); // fp [0.000000]
}


int main()
{
    // inf_test();

    // nan_test();

    // normalize_test();

    denormalize_test();

    return 0;
}