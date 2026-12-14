/* SPDX-License-Identifier: GPL-3.0-only
 * Original native stereo DSP, authored for VIBE. Parameter units and authored
 * presets are project data; no other effect implementation is used here. */
#include "full_dsp.h"
static const float frequencies[480]={20.0000000f,20.2909067f,20.5860447f,20.8854756f,21.1892619f,21.4974668f,21.8101547f,22.1273907f,22.4492410f,22.7757727f,23.1070539f,23.4431538f,23.7841423f,24.1300906f,24.4810709f,24.8371562f,25.1984210f,25.5649405f,25.9367911f,26.3140504f,26.6967971f,27.0851109f,27.4790729f,27.8787653f,28.2842712f,28.6956754f,29.1130637f,29.5365229f,29.9661415f,30.4020091f,30.8442165f,31.2928560f,31.7480210f,32.2098066f,32.6783091f,33.1536260f,33.6358566f,34.1251014f,34.6214624f,35.1250432f,35.6359487f,36.1542855f,36.6801617f,37.2136870f,37.7549725f,38.3041312f,38.8612776f,39.4265279f,40.0000000f,40.5818134f,41.1720895f,41.7709513f,42.3785238f,42.9949336f,43.6203093f,44.2547813f,44.8984819f,45.5515454f,46.2141079f,46.8863076f,47.5682846f,48.2601812f,48.9621417f,49.6743125f,50.3968420f,51.1298809f,51.8735822f,52.6281008f,53.3935942f,54.1702219f,54.9581459f,55.7575305f,56.5685425f,57.3913509f,58.2261273f,59.0730458f,59.9322831f,60.8040182f,61.6884330f,62.5857119f,63.4960421f,64.4196133f,65.3566181f,66.3072520f,67.2717132f,68.2502028f,69.2429249f,70.2500864f,71.2718975f,72.3085711f,73.3603235f,74.4273739f,75.5099450f,76.6082625f,77.7225553f,78.8530559f,80.0000000f,81.1636268f,82.3441789f,83.5419026f,84.7570475f,85.9898672f,87.2406186f,88.5095626f,89.7969639f,91.1030908f,92.4282157f,93.7726151f,95.1365692f,96.5203625f,97.9242835f,99.3486250f,100.7936840f,102.2597619f,103.7471644f,105.2562016f,106.7871883f,108.3404438f,109.9162918f,111.5150611f,113.1370850f,114.7827018f,116.4522546f,118.1460917f,119.8645662f,121.6080364f,123.3768660f,125.1714239f,126.9920842f,128.8392266f,130.7132363f,132.6145041f,134.5434264f,136.5004056f,138.4858498f,140.5001728f,142.5437949f,144.6171421f,146.7206469f,148.8547479f,151.0198900f,153.2165249f,155.4451106f,157.7061118f,160.0000000f,162.3272536f,164.6883579f,167.0838052f,169.5140951f,171.9797344f,174.4812372f,177.0191253f,179.5939277f,182.2061816f,184.8564315f,187.5452302f,190.2731384f,193.0407249f,195.8485669f,198.6972499f,201.5873680f,204.5195238f,207.4943287f,210.5124033f,213.5743767f,216.6808875f,219.8325836f,223.0301222f,226.2741700f,229.5654036f,232.9045093f,236.2921834f,239.7291323f,243.2160728f,246.7537321f,250.3428477f,253.9841683f,257.6784531f,261.4264725f,265.2290081f,269.0868529f,273.0008113f,276.9716995f,281.0003457f,285.0875898f,289.2342843f,293.4412938f,297.7094957f,302.0397801f,306.4330498f,310.8902212f,315.4122236f,320.0000000f,324.6545072f,329.3767157f,334.1676104f,339.0281902f,343.9594688f,348.9624745f,354.0382505f,359.1878555f,364.4123631f,369.7128630f,375.0904604f,380.5462768f,386.0814499f,391.6971339f,397.3944999f,403.1747360f,409.0390475f,414.9886575f,421.0248065f,427.1487533f,433.3617750f,439.6651672f,446.0602443f,452.5483400f,459.1308071f,465.8090185f,472.5843667f,479.4582646f,486.4321456f,493.5074641f,500.6856955f,507.9683366f,515.3569062f,522.8529450f,530.4580162f,538.1737058f,546.0016226f,553.9433990f,562.0006913f,570.1751796f,578.4685686f,586.8825877f,595.4189915f,604.0795601f,612.8660996f,621.7804423f,630.8244471f,640.0000000f,649.3090144f,658.7534315f,668.3352208f,678.0563804f,687.9189375f,697.9249489f,708.0765010f,718.3757109f,728.8247262f,739.4257260f,750.1809208f,761.0925536f,772.1628997f,783.3942677f,794.7889997f,806.3494719f,818.0780951f,829.9773150f,842.0496130f,854.2975067f,866.7235500f,879.3303344f,892.1204886f,905.0966799f,918.2616143f,931.6180370f,945.1687334f,958.9165292f,972.8642913f,987.0149283f,1001.3713910f,1015.9366733f,1030.7138124f,1045.7058901f,1060.9160325f,1076.3474115f,1092.0032451f,1107.8867981f,1124.0013826f,1140.3503592f,1156.9371371f,1173.7651753f,1190.8379829f,1208.1591202f,1225.7321993f,1243.5608847f,1261.6488943f,1280.0000000f,1298.6180287f,1317.5068629f,1336.6704415f,1356.1127608f,1375.8378751f,1395.8498978f,1416.1530021f,1436.7514218f,1457.6494525f,1478.8514520f,1500.3618417f,1522.1851072f,1544.3257994f,1566.7885354f,1589.5779995f,1612.6989439f,1636.1561902f,1659.9546300f,1684.0992260f,1708.5950133f,1733.4471001f,1758.6606687f,1784.2409772f,1810.1933598f,1836.5232286f,1863.2360740f,1890.3374668f,1917.8330584f,1945.7285826f,1974.0298565f,2002.7427820f,2031.8733465f,2061.4276249f,2091.4117801f,2121.8320650f,2152.6948230f,2184.0064903f,2215.7735962f,2248.0027653f,2280.7007184f,2313.8742743f,2347.5303506f,2381.6759658f,2416.3182405f,2451.4643986f,2487.1217694f,2523.2977885f,2560.0000000f,2597.2360574f,2635.0137258f,2673.3408830f,2712.2255216f,2751.6757502f,2791.6997956f,2832.3060042f,2873.5028437f,2915.2989050f,2957.7029040f,3000.7236834f,3044.3702144f,3088.6515988f,3133.5770709f,3179.1559989f,3225.3978877f,3272.3123803f,3319.9092599f,3368.1984521f,3417.1900267f,3466.8942002f,3517.3213375f,3568.4819544f,3620.3867197f,3673.0464571f,3726.4721481f,3780.6749336f,3835.6661168f,3891.4571652f,3948.0597130f,4005.4855639f,4063.7466930f,4122.8552498f,4182.8235603f,4243.6641300f,4305.3896461f,4368.0129805f,4431.5471924f,4496.0055306f,4561.4014369f,4627.7485486f,4695.0607012f,4763.3519317f,4832.6364809f,4902.9287972f,4974.2435387f,5046.5955770f,5120.0000000f,5194.4721149f,5270.0274516f,5346.6817660f,5424.4510431f,5503.3515004f,5583.3995912f,5664.6120084f,5747.0056873f,5830.5978100f,5915.4058080f,6001.4473668f,6088.7404288f,6177.3031977f,6267.1541417f,6358.3119978f,6450.7957755f,6544.6247606f,6639.8185198f,6736.3969041f,6834.3800534f,6933.7884003f,7034.6426750f,7136.9639089f,7240.7734394f,7346.0929142f,7452.9442962f,7561.3498672f,7671.3322336f,7782.9143304f,7896.1194261f,8010.9711278f,8127.4933861f,8245.7104996f,8365.6471206f,8487.3282599f,8610.7792922f,8736.0259611f,8863.0943847f,8992.0110611f,9122.8028738f,9255.4970971f,9390.1214024f,9526.7038633f,9665.2729619f,9805.8575944f,9948.4870774f,10093.1911541f,10240.0000000f,10388.9442298f,10540.0549032f,10693.3635321f,10848.9020862f,11006.7030008f,11166.7991825f,11329.2240168f,11494.0113747f,11661.1956199f,11830.8116160f,12002.8947335f,12177.4808576f,12354.6063954f,12534.3082834f,12716.6239956f,12901.5915509f,13089.2495213f,13279.6370396f,13472.7938082f,13668.7601067f,13867.5768006f,14069.2853500f,14273.9278177f,14481.5468787f,14692.1858285f,14905.8885923f,15122.6997344f,15342.6644672f,15565.8286607f,15792.2388522f,16021.9422557f,16254.9867722f,16491.4209992f,16731.2942412f,16974.6565199f,17221.5585844f,17472.0519222f,17726.1887694f,17984.0221222f,18245.6057475f,18510.9941942f,18780.2428048f,19053.4077266f,19330.5459237f,19611.7151887f,19896.9741548f,20000.0000000f};
static const float ratios[97]={0.2500000f,0.2573256f,0.2648658f,0.2726269f,0.2806155f,0.2888382f,0.2973018f,0.3060134f,0.3149803f,0.3242099f,0.3337100f,0.3434884f,0.3535534f,0.3639133f,0.3745768f,0.3855527f,0.3968503f,0.4084789f,0.4204482f,0.4327683f,0.4454494f,0.4585020f,0.4719372f,0.4857660f,0.5000000f,0.5146511f,0.5297315f,0.5452539f,0.5612310f,0.5776763f,0.5946036f,0.6120268f,0.6299605f,0.6484198f,0.6674199f,0.6869768f,0.7071068f,0.7278266f,0.7491535f,0.7711054f,0.7937005f,0.8169577f,0.8408964f,0.8655366f,0.8908987f,0.9170040f,0.9438743f,0.9715319f,1.0000000f,1.0293022f,1.0594631f,1.0905077f,1.1224620f,1.1553527f,1.1892071f,1.2240535f,1.2599210f,1.2968396f,1.3348399f,1.3739536f,1.4142136f,1.4556532f,1.4983071f,1.5422108f,1.5874011f,1.6339155f,1.6817928f,1.7310731f,1.7817974f,1.8340081f,1.8877486f,1.9430639f,2.0000000f,2.0586045f,2.1189262f,2.1810155f,2.2449241f,2.3107054f,2.3784142f,2.4481071f,2.5198421f,2.5936791f,2.6696797f,2.7479073f,2.8284271f,2.9113064f,2.9966142f,3.0844217f,3.1748021f,3.2678309f,3.3635857f,3.4621462f,3.5635949f,3.6680162f,3.7754973f,3.8861278f,4.0000000f};
static const float notes[73]={65.4063913f,69.2956577f,73.4161920f,77.7817459f,82.4068892f,87.3070578f,92.4986056f,97.9988590f,103.8261744f,110.0000000f,116.5409403f,123.4708253f,130.8127826f,138.5913154f,146.8323839f,155.5634918f,164.8137784f,174.6141156f,184.9972113f,195.9977179f,207.6523487f,219.9999999f,233.0818807f,246.9416505f,261.6255652f,277.1826309f,293.6647678f,311.1269836f,329.6275568f,349.2282313f,369.9944226f,391.9954358f,415.3046974f,439.9999998f,466.1637613f,493.8833011f,523.2511304f,554.3652617f,587.3295356f,622.2539672f,659.2551136f,698.4564626f,739.9888451f,783.9908717f,830.6093948f,879.9999997f,932.3275227f,987.7666021f,1046.5022608f,1108.7305235f,1174.6590712f,1244.5079344f,1318.5102271f,1396.9129252f,1479.9776903f,1567.9817433f,1661.2187897f,1759.9999993f,1864.6550454f,1975.5332043f,2093.0045216f,2217.4610470f,2349.3181424f,2489.0158688f,2637.0204543f,2793.8258504f,2959.9553806f,3135.9634866f,3322.4375794f,3519.9999986f,3729.3100907f,3951.0664085f,4186.0090432f};
static const float ceilings[121]={0.2511886f,0.2540973f,0.2570396f,0.2600160f,0.2630268f,0.2660725f,0.2691535f,0.2722701f,0.2754229f,0.2786121f,0.2818383f,0.2851018f,0.2884032f,0.2917427f,0.2951209f,0.2985383f,0.3019952f,0.3054921f,0.3090295f,0.3126079f,0.3162278f,0.3198895f,0.3235937f,0.3273407f,0.3311311f,0.3349654f,0.3388442f,0.3427678f,0.3467369f,0.3507519f,0.3548134f,0.3589219f,0.3630781f,0.3672823f,0.3715352f,0.3758374f,0.3801894f,0.3845918f,0.3890451f,0.3935501f,0.3981072f,0.4027170f,0.4073803f,0.4120975f,0.4168694f,0.4216965f,0.4265795f,0.4315191f,0.4365158f,0.4415704f,0.4466836f,0.4518559f,0.4570882f,0.4623810f,0.4677351f,0.4731513f,0.4786301f,0.4841724f,0.4897788f,0.4954502f,0.5011872f,0.5069907f,0.5128614f,0.5188000f,0.5248075f,0.5308844f,0.5370318f,0.5432503f,0.5495409f,0.5559043f,0.5623413f,0.5688529f,0.5754399f,0.5821032f,0.5888437f,0.5956621f,0.6025596f,0.6095369f,0.6165950f,0.6237348f,0.6309573f,0.6382635f,0.6456542f,0.6531306f,0.6606934f,0.6683439f,0.6760830f,0.6839116f,0.6918310f,0.6998420f,0.7079458f,0.7161434f,0.7244360f,0.7328245f,0.7413102f,0.7498942f,0.7585776f,0.7673615f,0.7762471f,0.7852356f,0.7943282f,0.8035261f,0.8128305f,0.8222426f,0.8317638f,0.8413951f,0.8511380f,0.8609938f,0.8709636f,0.8810489f,0.8912509f,0.9015711f,0.9120108f,0.9225714f,0.9332543f,0.9440609f,0.9549926f,0.9660509f,0.9772372f,0.9885531f,1.0000000f};

static float ab(float x){return x<0?-x:x;}
static float clamp(float x,float a,float b){return x<a?a:x>b?b:x;}
static float safe(float x){union{float f;uint32_t u;}v={.f=x};return (v.u&0x7f800000u)==0x7f800000u?0:clamp(x,-1,1);}
/* A wet-only soft knee: unity below 0.85, smooth bounded peaks above.
 * Do not apply to unprocessed dry audio or change authored preset data. */
static float wet_bound(float x){union{float f;uint32_t u;}v={.f=x};if((v.u&0x7f800000u)==0x7f800000u)return 0;float a=ab(x);if(a<=0.85f)return x;float d=a-0.85f;float y=0.85f+0.145f*d/(0.145f+d);return x<0?-y:y;}
static float mix(float a,float b,float q){return a+(b-a)*q;}
static float frac(float p){if(p<0)p+=1;return p-(unsigned)p;}
static float tri(float p){return 1-4*ab(frac(p)-0.5f);}
static float sinp(float p){float x=2*frac(p)-1;float y=4*x*(1-ab(x));return -(0.225f*(y*ab(y)-y)+y);}
static float osc(float p,unsigned wave){p=frac(p);return wave==1?(p<0.5f?1:-1):wave==2?2*p-1:wave==3?1-2*p:sinp(p);}
static float slew(float x,float y,float d){float v=y-x;return x+clamp(v,-d,d);}
static float hz(unsigned v){return frequencies[v<480?v:479];}
static float offhz(unsigned v){return hz(v?v-1:0);}
static float pole(float f,float rate){return clamp(6.2831853f*f/(rate+6.2831853f*f),0.00001f,0.98f);}
static float filt(float *z,float x,float a){*z+=a*(x-*z);return *z;}
static float balance(float x,unsigned pan,unsigned channel){float p=((float)pan-100)/100;return x*(channel==0?1-clamp(p,0,1):1+clamp(p,-1,0));}
static void width(float *l,float *r,float w){float m=(*l+*r)*0.5f,d=(*l-*r)*0.5f*w;*l=m+d;*r=m-d;}
static unsigned quality(unsigned q){return q?1u<<(q+2u):1u;}
static void write_ring(int16_t *l,int16_t *r,unsigned cap,pfx_fx_state *z,float a,float b,unsigned dec){
    if(z->quality!=dec){z->quality=dec;z->write=z->valid=z->tick=0;z->sum[0]=z->sum[1]=0;}
    z->sum[0]+=safe(a);z->sum[1]+=safe(b);
    if(++z->tick>=dec){l[z->write]=(int16_t)(clamp(z->sum[0]/dec,-1,0.999969f)*32768);
        r[z->write]=(int16_t)(clamp(z->sum[1]/dec,-1,0.999969f)*32768);
        z->write=(z->write+1)&(cap-1);if(z->valid<cap)++z->valid;z->tick=0;z->sum[0]=z->sum[1]=0;}
}
static float read_ring(const int16_t *r,unsigned cap,const pfx_fx_state *z,float back,float fallback){
    if(back<1)back=1;
    if(back+2>z->valid)return fallback;
    unsigned n=(unsigned)back;float f=back-n;
    unsigned i=(z->write+cap-n)&(cap-1),j=(i+cap-1)&(cap-1);
    return mix(r[i]/32768.0f,r[j]/32768.0f,f);
}
static float curved(float x,float amt){return mix(x*x,x*(2-x),amt);}
static float fade(float p,float length,float edge){return clamp(p/edge,0,1)*clamp((length-p)/edge,0,1);}
static void coeff(pfx_biquad *b,float f,float q,float rate,unsigned mode){
    float p=clamp(f/rate,0.0001f,0.45f);
    float sn=sinp(p),cs=sinp(p+0.25f),alpha=sn/(2*q),d=1/(1+alpha);
    float a=mode==0?(1-cs)*0.5f:mode==1?(1+cs)*0.5f:mode==2?alpha:1;
    b->b0=a*d;b->b1=(mode==0?2*a:mode==1?-2*a:mode==2?0:-2*cs)*d;b->b2=(mode==2?-a:a)*d;
    b->a1=-2*cs*d;b->a2=(1-alpha)*d;
}
static float bi(pfx_biquad *b,float x){float y=b->b0*x+b->z1;b->z1=clamp(b->b1*x-b->a1*y+b->z2,-4,4);b->z2=clamp(b->b2*x-b->a2*y,-4,4);return clamp(y,-4,4);}
void full_init(pfx_full_dsp *s,float rate){unsigned char *p=(unsigned char *)s;for(unsigned i=0;i<sizeof *s;++i)p[i]=0;s->rate=rate;s->master=1;}
static void loop_fx(pfx_full_dsp *s,unsigned f,const uint16_t *v,float bpm,float *a,float *b,int active,int wrap){
    pfx_fx_state *z=&s->fx[f];unsigned dec=quality(v[7]);int16_t *l=s->captures[f][0],*r=s->captures[f][1];
    float base=s->rate*240/(bpm*(float)(1u<<v[0])*dec);
    unsigned needed=(unsigned)clamp(base+2,32,PFX_CAP);
    if(!active||z->quality!=dec||(!z->age&&z->valid<needed)){z->age=0;write_ring(l,r,PFX_CAP,z,*a,*b,dec);return;}
    if(!z->age||wrap){z->read=0;z->cycle=0;z->span=clamp(base,8,(float)z->valid-2);}
    ++z->age;
    float swing=(v[5]-25.0f)/100,delta=f==0?(v[2]-25.0f)/100:0;
    float span=clamp(z->span*(1+(z->cycle&1?swing:-swing)+delta*((int)(z->cycle&3)-1.5f)),8,(float)z->valid-2);
    float p=clamp(z->read/span,0,1);
    float speed=f==0?(v[1]-200.0f)/100:mix((v[1]+25.0f)/100,(v[2]+25.0f)/100,curved(p,v[3]/100.0f));
    if(speed==0){*a=*b=0;return;}
    float back=speed<0?1+z->read:span-z->read+1;
    float edge=clamp(s->rate*0.003f/dec,1,span/4);
    float seam=fade(z->read,span,edge);
    float env=v[4]>=100?1:clamp((1-p)/(1-v[4]/100.0f),0,1);
    float al=speed==0?0:read_ring(l,PFX_CAP,z,back,*a)*env*v[6]/100;
    float ar=speed==0?0:read_ring(r,PFX_CAP,z,back,*b)*env*v[6]/100;
    if(f==0){al=balance(al,v[3],0);ar=balance(ar,v[3],1);}
    *a=mix(*a,al,seam);*b=mix(*b,ar,seam);
    z->read+=ab(speed)/dec;
    if(z->read>=span){z->read=0;++z->cycle;}
}
static void grain_fx(pfx_full_dsp *s,const uint16_t *v,float *a,float *b,int active){
    pfx_fx_state *z=&s->fx[2];int16_t *l=s->captures[2][0],*r=s->captures[2][1];
    write_ring(l,r,PFX_CAP,z,*a,*b,1);
    if(!active){z->phase[0]=0;return;}
    float length=(256+16*v[0])*s->rate/44118,rate=ratios[v[1]]*(50+v[2])/100;
    float pos=z->phase[0],out[2]={0,0},total=0;
    unsigned heads=v[3]>50?3:2;
    for(unsigned k=0;k<heads;++k){
        float p=frac(pos+(float)k/heads);float w=1-ab(2*p-1);
        w=mix(w,w*w,v[6]/100.0f);if(k==2)w*=2*(v[3]-50)/100.0f;else if(k==1&&v[3]<50)w*=0.25f+1.5f*v[3]/100;
        float offset=length*(0.5f*k+v[5]/100.0f*0.8f*tri(frac(pos+0.37f*k)));
        float back=length*(4+(1-rate)*p)+offset;
        out[0]+=w*read_ring(l,PFX_CAP,z,back,*a);out[1]+=w*read_ring(r,PFX_CAP,z,back+length*v[4]/400,*b);total+=w;
    }
    if(total>0.0001f){*a=out[0]/total;*b=out[1]/total;width(a,b,v[4]/100.0f);}
    z->phase[0]=frac(pos+1/length);
}
static void vinyl_fx(pfx_full_dsp *s,const uint16_t *v,float bpm,float *a,float *b,int active,int wrap){
    pfx_fx_state *z=&s->fx[4];int16_t *l=s->captures[3][0],*r=s->captures[3][1];
    write_ring(l,r,PFX_CAP,z,*a,*b,1);
    if(!active){z->age=0;z->read=0;return;}
    if(wrap){z->age=0;z->read=0;}
    if(!v[0])return;
    float duration=s->rate*(v[6]==2?v[0]*0.005f:v[0]*0.01f*60/bpm);
    /* Independent slope and curvature warps; center is neutral for each. */
    float p=clamp(z->age++/duration,0,1),shape=curved(curved(p,v[1]/100.0f),v[4]/100.0f);
    float speed=v[6]==1?shape:1-shape;
    z->phase[0]=frac(z->phase[0]+(v[3]+1)*0.25f*bpm/(60*s->rate));
    z->read=clamp(z->read+1-speed,0,PFX_CAP-4);
    float back=1+z->read+v[2]*0.01f*s->rate*0.025f*(1+sinp(z->phase[0]));
    float amp=v[6]==1?clamp(p*10,0,1):clamp(speed*(1+v[7]/25.0f),0,1);
    if(v[5])amp*=clamp((1-frac(z->phase[0]*v[5]))*(2+v[7]/10.0f),0,1);
    if(v[6]==1&&p>=1){z->read*=0.999f;}
    *a=read_ring(l,PFX_CAP,z,back,*a)*amp;*b=read_ring(r,PFX_CAP,z,back,*b)*amp;
}
static void ring_fx(pfx_full_dsp *s,const uint16_t *v,float bpm,float *a,float *b){
    pfx_fx_state *z=&s->fx[3];
    z->phase[1]=frac(z->phase[1]+(v[2]+1)*0.25f*bpm/(60*s->rate));
    float f=clamp(hz(v[0])+5*v[1]*sinp(z->phase[1]),1,s->rate*0.4f);
    z->phase[0]=frac(z->phase[0]+f/s->rate);
    *a=safe(*a*osc(z->phase[0],v[5])*(100+v[4])/100);
    *b=safe(*b*osc(z->phase[0]+v[3]/360.0f,v[5])*(100+v[4])/100);
}
static void spectrum_fx(pfx_full_dsp *s,const uint16_t *v,float bpm,float *a,float *b){
    pfx_fx_state *z=&s->fx[5];int16_t *l=s->lines[0][0],*r=s->lines[0][1];float out[2]={0,0};
    unsigned bands=v[5]+1;float base=s->rate*(v[7]==1?60/bpm/32*(0.25f+v[0]/25.0f):0.001f+v[0]*0.00022f);
    for(unsigned ch=0;ch<2;++ch)for(unsigned k=0;k<bands;++k){
        float d=base*(1+k*(v[7]==2?0.12f:0.5f+v[2]/100.0f));
        float y=read_ring(ch?r:l,PFX_SHORT,z,d,0);
        float cf=pole(100+v[4]*40+(v[7]==2?90:400)*k,s->rate);
        float q=filt(&z->f[ch][k],y,cf);out[ch]+=(q+(y-q)*v[1]/100.0f)/bands;
    }
    write_ring(l,r,PFX_SHORT,z,*a*v[3]/100+out[0]*v[1]*0.007f,*b*v[3]/100+out[1]*v[1]*0.007f,1);
    *a=balance(out[0],v[6],0);*b=balance(out[1],v[6],1);
}
static void tonal_fx(pfx_full_dsp *s,const uint16_t *v,float *a,float *b){
    pfx_fx_state *z=&s->fx[6];int16_t *l=s->lines[1][0],*r=s->lines[1][1];
    float q[2]={read_ring(l,PFX_SHORT,z,s->rate/notes[v[0]],0),read_ring(r,PFX_SHORT,z,s->rate/notes[v[0]+v[2]],0)};
    if(v[5])for(unsigned ch=0;ch<2;++ch){float x=q[ch];q[ch]=mix(filt(&z->f[ch][0],x,pole(offhz(v[5]),s->rate)),x,v[6]/100.0f);}
    float feedback=v[1]/100.0f,excite=v[4]/100.0f*(1-0.55f*feedback);
    write_ring(l,r,PFX_SHORT,z,wet_bound(*a*excite+q[0]*feedback),wet_bound(*b*excite+q[1]*feedback),1);
    *a=q[0];*b=q[1];width(a,b,v[3]/100.0f);
}
static void crush_fx(pfx_full_dsp *s,const uint16_t *v,float *a,float *b){
    pfx_fx_state *z=&s->fx[7];float x[2]={*a,*b};unsigned n=1u<<(15-v[0]);
    if(z->hold==0){for(unsigned ch=0;ch<2;++ch){
        float low=filt(&z->f[ch][0],x[ch],pole(200,s->rate)),mid=filt(&z->f[ch][1],x[ch],pole(3000,s->rate));
        float y=clamp((low*v[3]+(mid-low)*v[4]+(x[ch]-mid)*v[5])*(100+v[2])/10000,-1,0.999969f);
        z->held[ch]=(float)(int)(y*n)/n;
    }z->hold=v[1]+1;}
    --z->hold;*a=z->held[0];*b=z->held[1];
}
static void filter_fx(pfx_full_dsp *s,const uint16_t *v,float *a,float *b,int first){
    static const unsigned form[9][2]={{300,870},{450,800},{700,1200},{800,1500},{500,1400},{300,1800},{660,1900},{500,2300},{270,2300}};
    pfx_fx_state *z=&s->fx[8];float f=hz(v[0]),q=0.55f+v[2]*0.075f;unsigned mode=v[1];
    unsigned type=mode<3?mode:mode<8?(mode==4?0:mode==5?1:mode==6?3:2):mode<12?(mode==8?0:mode==9?1:mode==10?3:2):0;
    if(first)for(unsigned ch=0;ch<2;++ch){
        coeff(&z->bi[ch][0],f,q,s->rate,type);coeff(&z->bi[ch][1],f,q,s->rate,type);
        for(unsigned j=0;j<2;++j){coeff(&z->bi[ch][2+j],form[v[4]][j],2+v[6]*0.08f,s->rate,2);coeff(&z->bi[ch][4+j],form[v[5]][j],2+v[6]*0.08f,s->rate,2);}
    }
    float x[2]={*a,*b};float out[2];
    for(unsigned ch=0;ch<2;++ch){
        float y=x[ch];
        if(mode<3){float lo=filt(&z->f[ch][0],safe(y-z->f[ch][1]*v[2]*0.008f),pole(f,s->rate));float bp=lo-filt(&z->f[ch][1],lo,pole(f*0.4f,s->rate));y=mode==0?lo:mode==1?y-lo:bp;}
        else if(mode==3){float u=read_ring(s->lines[4][ch],PFX_SHORT,z,s->rate/f,0);y=safe(y-u*(0.2f+v[2]*0.008f));}
        else if(mode<12){y=bi(&z->bi[ch][0],y);if(mode>=8)y=bi(&z->bi[ch][1],y);}
        else{unsigned poles=mode-10;float u=safe(y-z->f[ch][poles-1]*v[2]*0.018f);for(unsigned j=0;j<poles;++j)u=filt(&z->f[ch][j],u,pole(f,s->rate));y=mode==15?y-u:u;}
        if(v[3]){float va=(bi(&z->bi[ch][2],x[ch])+bi(&z->bi[ch][3],x[ch]))*0.7f,vb=(bi(&z->bi[ch][4],x[ch])+bi(&z->bi[ch][5],x[ch]))*0.7f;y=mix(y,mix(va,vb,v[7]/100.0f),v[3]/100.0f);}
        out[ch]=wet_bound(y);
    }if(mode==3)write_ring(s->lines[4][0],s->lines[4][1],PFX_SHORT,z,safe(x[0]+out[0]*v[2]*0.005f),safe(x[1]+out[1]*v[2]*0.005f),1);*a=out[0];*b=out[1];
}
static void phaser_fx(pfx_full_dsp *s,const uint16_t *v,float bpm,float *a,float *b){
    pfx_fx_state *z=&s->fx[9];z->phase[0]=frac(z->phase[0]+(v[4]+1)*0.25f*bpm/(60*s->rate));
    float x[2]={*a,*b};for(unsigned ch=0;ch<2;++ch){
        float f=hz(v[0])*clamp(1+v[1]*0.009f*sinp(z->phase[0]+ch*v[5]/360.0f),0.05f,2);
        float k=clamp((1-pole(f,s->rate))/(1+pole(f,s->rate)),-0.95f,0.95f);
        float y=safe(x[ch]+z->smooth[ch]*(v[2]-67.0f)/100);
        for(unsigned j=0;j<=v[3];++j){float o=-k*y+z->f[ch][j];z->f[ch][j]=y+k*o;y=o;}
        z->smooth[ch]=safe(y);x[ch]=0.5f*(x[ch]+y);
    }*a=x[0];*b=x[1];
}
static void mod_fx(pfx_full_dsp *s,const uint16_t *v,float bpm,float *a,float *b){
    pfx_fx_state *z=&s->fx[10];int16_t *l=s->lines[2][0],*r=s->lines[2][1];
    z->phase[0]=frac(z->phase[0]+(v[0]+1)*0.25f*bpm/(60*s->rate));float y[2];
    for(unsigned ch=0;ch<2;++ch){
        float d=s->rate*((v[2]+1)*0.001f+v[1]*0.00005f*(1+sinp(z->phase[0]+ch*v[4]/360.0f)));
        y[ch]=read_ring(ch?r:l,PFX_SHORT,z,d,0);
        if(v[7]!=1){float u=filt(&z->f[ch][0],y[ch],pole(hz(v[5]),s->rate));float f=v[7]==0?u:y[ch]-u;y[ch]=mix(f,y[ch],v[6]/100.0f);}
    }
    float fb=(v[3]-90.0f)/100;
    write_ring(l,r,PFX_SHORT,z,*a+y[0]*fb,*b+y[1]*fb,1);
    *a=mix(*a,y[0],0.7f);*b=mix(*b,y[1],0.7f);
}
static void delay_fx(pfx_full_dsp *s,const uint16_t *v,float bpm,float *a,float *b,int active){
    pfx_fx_state *z=&s->fx[11];unsigned dec=quality(v[7]);int16_t *l=s->echo[0],*r=s->echo[1];
    if(z->quality!=dec){z->valid=0;}
    float d[2]={s->rate*240/(bpm*(1u<<v[0])*dec),s->rate*240/(bpm*(1u<<v[2])*dec)};
    for(unsigned ch=0;ch<2;++ch)d[ch]=clamp(d[ch],2,PFX_ECHO-3);
    float y[2]={read_ring(l,PFX_ECHO,z,d[0],0),read_ring(r,PFX_ECHO,z,d[1],0)},fb[2]={y[0],y[1]};
    if(v[3]!=24){float pitch=ratios[v[3]+24],span=s->rate*0.018f/dec;
        z->phase[0]=frac(z->phase[0]+ab(1-pitch)/(span*dec+1));
        float p=z->phase[0],q=frac(p+0.5f),w=1-ab(2*p-1);
        for(unsigned ch=0;ch<2;++ch){const int16_t *buf=ch?r:l;
            float a0=pitch>1?1-p:p,b0=pitch>1?1-q:q;
            fb[ch]=w*read_ring(buf,PFX_ECHO,z,d[ch]+span*a0,y[ch])+(1-w)*read_ring(buf,PFX_ECHO,z,d[ch]+span*b0,y[ch]);}
    }
    for(unsigned ch=0;ch<2;++ch)if(v[5])fb[ch]=mix(filt(&z->f[ch][0],fb[ch],pole(offhz(v[5]),s->rate)),fb[ch],v[6]/100.0f);
    float cross=v[4]/100.0f,feedback=v[1]/100.0f;
    write_ring(l,r,PFX_ECHO,z,(active?*a:0)+mix(fb[0],fb[1],cross)*feedback,(active?*b:0)+mix(fb[1],fb[0],cross)*feedback,dec);
    *a=y[0];*b=y[1];
}
static void reverb_fx(pfx_full_dsp *s,const uint16_t *v,float *a,float *b,int active){
    pfx_fx_state *z=&s->fx[12];int16_t *l=s->lines[3][0],*r=s->lines[3][1];float y[2]={0,0};
    float size=(600+25*v[0])*s->rate/44118,predelay=v[3]*s->rate*0.001f;
    const float taps[4]={0.71f,1.07f,1.37f,1.83f};
    for(unsigned ch=0;ch<2;++ch)for(unsigned j=0;j<4;++j)y[ch]+=read_ring(ch?r:l,PFX_SHORT,z,predelay+size*taps[j]*(ch?1.09f:1),0)*0.25f;
    float d=0.05f+0.9f*(1-v[1]/100.0f);
    float fl=filt(&z->smooth[0],y[0],d),fr=filt(&z->smooth[1],y[1],d);
    write_ring(l,r,PFX_SHORT,z,(active?*a:0)+0.62f*(fl+0.25f*fr),(active?*b:0)+0.62f*(fr-0.25f*fl),1);
    for(unsigned ch=0;ch<2;++ch){if(v[5])y[ch]-=filt(&z->f[ch][0],y[ch],pole(offhz(v[5]),s->rate));if(v[6])y[ch]=filt(&z->f[ch][1],y[ch],pole(offhz(v[6]),s->rate));}
    *a=balance(y[0],v[4],0);*b=balance(y[1],v[4],1);width(a,b,v[2]/100.0f);
}
static void level_fx(pfx_full_dsp *s,const uint16_t *v,float bpm,float *a,float *b){
    pfx_fx_state *z=&s->fx[13];float l=1,r=1;
    if(v[0]==6)l=r=v[1]/100.0f;
    else{
        unsigned rate=v[1]>63?63:v[1];z->phase[0]=frac(z->phase[0]+(rate+1)*0.25f*bpm/(60*s->rate));
        if(v[0]<4){float duty=0.25f+v[0]*0.125f;z->gate=slew(z->gate,z->phase[0]<duty?1:0,1/(s->rate*0.002f));l=r=z->gate;}
        else if(v[0]==4)l=r=0.5f+0.5f*sinp(z->phase[0]);else {float p=sinp(z->phase[0]);l=1-clamp(p,0,1);r=1+clamp(p,-1,0);}
    }
    float gain=v[2]*(100+v[4])/10000.0f,ceiling=ceilings[v[5]];
    *a=balance(*a*l*gain,v[3],0);*b=balance(*b*r*gain,v[3],1);width(a,b,v[6]/100.0f);
    *a=clamp(*a,-ceiling,ceiling);*b=clamp(*b,-ceiling,ceiling);
}
void full_process(pfx_full_dsp *s,const uint16_t values[PFX_LANES][9],unsigned mask,float bpm,const float *dry_l,const float *dry_r,float *left,float *right,unsigned n,float master,int wrap){
    float rate=s->rate,delta=1/(rate*0.004f);
    bpm=clamp(bpm,40,999);
    for(unsigned f=0;f<14;++f){
        unsigned lane=pfx_lane_for_core[f];const uint16_t *v=values[lane];pfx_fx_state *z=&s->fx[f];int active=(mask&(1u<<lane))!=0;
        float target=active?v[8]/100.0f:0;
        if(f==11||f==12){if(active)z->tail=(unsigned)(rate*5);else if(z->tail>n)z->tail-=n;else z->tail=0;if(z->tail)target=v[8]/100.0f;}
        if(!active&&z->gain<=0&&target<=0&&f!=0&&f!=1&&f!=2&&f!=4){z->age=0;if(f==7)z->hold=0;continue;}
        for(unsigned i=0;i<n;++i){
            float a=left[i],b=right[i],x=a,y=b;
            z->gain=slew(z->gain,target,delta);
            int on=active||z->gain>0;
            switch(f){
                case 0:case 1:loop_fx(s,f,v,bpm,&a,&b,on,wrap&&i==0);break;
                case 2:grain_fx(s,v,&a,&b,on);break;
                case 3:ring_fx(s,v,bpm,&a,&b);break;
                case 4:vinyl_fx(s,v,bpm,&a,&b,on,wrap&&i==0);break;
                case 5:spectrum_fx(s,v,bpm,&a,&b);break;
                case 6:tonal_fx(s,v,&a,&b);break;
                case 7:crush_fx(s,v,&a,&b);break;
                case 8:filter_fx(s,v,&a,&b,i==0);break;
                case 9:phaser_fx(s,v,bpm,&a,&b);break;
                case 10:mod_fx(s,v,bpm,&a,&b);break;
                case 11:delay_fx(s,v,bpm,&a,&b,active);break;
                case 12:reverb_fx(s,v,&a,&b,active);break;
                case 13:level_fx(s,v,bpm,&a,&b);break;
            }
            if(f==11||f==12){z->gate=slew(z->gate,active?1:0,delta);left[i]=z->gain>0?wet_bound(x*(1-z->gate*z->gain)+a*z->gain):x;right[i]=z->gain>0?wet_bound(y*(1-z->gate*z->gain)+b*z->gain):y;}
            else if(z->gain>0){left[i]=wet_bound(mix(x,a,z->gain));right[i]=wet_bound(mix(y,b,z->gain));}
        }
    }
    for(unsigned i=0;i<n;++i){
        s->master=slew(s->master,master,delta);
        left[i]=safe(mix(dry_l?dry_l[i]:0,left[i],s->master));
        right[i]=safe(mix(dry_r?dry_r[i]:dry_l?dry_l[i]:0,right[i],s->master));
    }
}
