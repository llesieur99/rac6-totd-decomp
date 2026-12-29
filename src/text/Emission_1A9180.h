struct Emission {
    int kind;
    float f_4, f_8;
    float f_c, f_10, f_14, f_18, f_1c, f_20;
};
struct EmissionSet {
    unsigned long long ready;
    Emission item[4];
};
struct Emissions {
    unsigned long long ready_single;
    Emission single;
    unsigned int pad_2c;
    EmissionSet first;
    unsigned long long ready_second;
    Emission second;
    unsigned int pad_f4;
    EmissionSet third;
};
extern unsigned int g_106755B0;

static inline unsigned int next_random(void)
{
    unsigned int v = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = v >> 1;
    return g_106755B0;
}

static inline float random_between(float low, float high)
{
    float unit = (next_random() >> 7) * (1.f / 16777216.f);
    return unit * (high - low) + low;
}

static inline void set(Emission &e, int kind, float c, float d, float f, float x, float y, float z)
{
    e.kind = kind;
    e.f_4 = 0.0f;
    e.f_8 = 0.0f;
    e.f_c = c;
    e.f_10 = d;
    e.f_14 = f;
    e.f_18 = x;
    e.f_1c = y;
    e.f_20 = z;
}
