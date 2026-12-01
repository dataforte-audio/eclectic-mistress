// generated from file 'src/eclecticmistress.dsp' by dsp2cc:
// Code generated with Faust 2.85.9 (https://faust.grame.fr)


namespace eclecticmistress {

class Dsp: public PluginLV2 {
private:
	uint32_t fSampleRate;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT	*fHslider0_;
	double fRec0[2];
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT	*fEntry0_;
	double fConst0;
	double fConst1;
	FAUSTFLOAT fCheckbox0;
	FAUSTFLOAT	*fCheckbox0_;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT	*fHslider1_;
	double fRec2[2];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT	*fHslider2_;
	double fRec4[2];
	double fConst2;
	double fRec3[2];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT	*fHslider3_;
	double fRec6[2];
	int IOTA0;
	int iConst3;
	double fConst4;
	double fConst5;
	double fConst6;
	double fConst7;
	double fConst8;
	double fConst9;
	double fConst10;
	double fRec7[3];
	double fVec0[1024];
	double fConst11;
	double fRec5[4096];
	double fRec1[3];
	double fRec9[3];
	double fRec8[3];
	double fRec11[3];
	double fRec10[3];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT	*fHslider4_;
	double fRec12[2];
	double fConst12;
	double fConst13;
	double fConst14;
	double fConst15;
	double fConst16;
	double fConst17;
	int iConst18;
	double fRec13[3];
	double fConst19;
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT	*fEntry1_;
	double fRec14[3];
	double fRec16[3];
	double fRec15[3];
	double fRec18[3];
	double fRec17[3];

	void connect(uint32_t port,void* data);
	void clear_state_f();
	void init(uint32_t sample_rate);
	void compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1);

	static void clear_state_f_static(PluginLV2*);
	static void init_static(uint32_t sample_rate, PluginLV2*);
	static void compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2*);
	static void del_instance(PluginLV2 *p);
	static void connect_static(uint32_t port,void* data, PluginLV2 *p);
public:
	Dsp();
	~Dsp();
};



Dsp::Dsp()
	: PluginLV2() {
	version = PLUGINLV2_VERSION;
	id = "eclecticmistress";
	name = N_("Eclectic Mistress");
	mono_audio = 0;
	stereo_audio = compute_static;
	set_samplerate = init_static;
	activate_plugin = 0;
	connect_ports = connect_static;
	clear_state = clear_state_f_static;
	delete_instance = del_instance;
}

Dsp::~Dsp() {
}

inline void Dsp::clear_state_f()
{
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) fRec0[l0] = 0.0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) fRec2[l1] = 0.0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec4[l2] = 0.0;
	for (int l3 = 0; l3 < 2; l3 = l3 + 1) fRec3[l3] = 0.0;
	for (int l4 = 0; l4 < 2; l4 = l4 + 1) fRec6[l4] = 0.0;
	for (int l5 = 0; l5 < 3; l5 = l5 + 1) fRec7[l5] = 0.0;
	for (int l6 = 0; l6 < 1024; l6 = l6 + 1) fVec0[l6] = 0.0;
	for (int l7 = 0; l7 < 4096; l7 = l7 + 1) fRec5[l7] = 0.0;
	for (int l8 = 0; l8 < 3; l8 = l8 + 1) fRec1[l8] = 0.0;
	for (int l9 = 0; l9 < 3; l9 = l9 + 1) fRec9[l9] = 0.0;
	for (int l10 = 0; l10 < 3; l10 = l10 + 1) fRec8[l10] = 0.0;
	for (int l11 = 0; l11 < 3; l11 = l11 + 1) fRec11[l11] = 0.0;
	for (int l12 = 0; l12 < 3; l12 = l12 + 1) fRec10[l12] = 0.0;
	for (int l13 = 0; l13 < 2; l13 = l13 + 1) fRec12[l13] = 0.0;
	for (int l14 = 0; l14 < 3; l14 = l14 + 1) fRec13[l14] = 0.0;
	for (int l15 = 0; l15 < 3; l15 = l15 + 1) fRec14[l15] = 0.0;
	for (int l16 = 0; l16 < 3; l16 = l16 + 1) fRec16[l16] = 0.0;
	for (int l17 = 0; l17 < 3; l17 = l17 + 1) fRec15[l17] = 0.0;
	for (int l18 = 0; l18 < 3; l18 = l18 + 1) fRec18[l18] = 0.0;
	for (int l19 = 0; l19 < 3; l19 = l19 + 1) fRec17[l19] = 0.0;
}

void Dsp::clear_state_f_static(PluginLV2 *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(uint32_t sample_rate)
{
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
	fConst1 = 3.141592653589793 / fConst0;
	fConst2 = 1.0 / fConst0;
	iConst3 = static_cast<int>(0.012 * fConst0) + 2;
	fConst4 = std::tan(942.4777960769379 / fConst0);
	fConst5 = mydsp_faustpower2_f(fConst4);
	fConst6 = 2.0 * (1.0 - 1.0 / fConst5);
	fConst7 = 1.0 / fConst4;
	fConst8 = (fConst7 + -1.414213562373095) / fConst4 + 1.0;
	fConst9 = (fConst7 + 1.414213562373095) / fConst4 + 1.0;
	fConst10 = 1.0 / fConst9;
	fConst11 = 1.0 / (fConst5 * fConst9);
	fConst12 = std::tan(18849.55592153876 / fConst0);
	fConst13 = 2.0 * (1.0 - 1.0 / mydsp_faustpower2_f(fConst12));
	fConst14 = 1.0 / fConst12;
	fConst15 = (fConst14 + -1.414213562373095) / fConst12 + 1.0;
	fConst16 = (fConst14 + 1.414213562373095) / fConst12 + 1.0;
	fConst17 = 1.0 / fConst16;
	iConst18 = static_cast<int>(0.005 * fConst0) + 2;
	fConst19 = 0.005 / fConst16;
	IOTA0 = 0;
	clear_state_f();
}

void Dsp::init_static(uint32_t sample_rate, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

void always_inline Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1)
{
#define fHslider0 (*fHslider0_)
#define fEntry0 (*fEntry0_)
#define fCheckbox0 (*fCheckbox0_)
#define fHslider1 (*fHslider1_)
#define fHslider2 (*fHslider2_)
#define fHslider3 (*fHslider3_)
#define fHslider4 (*fHslider4_)
#define fEntry1 (*fEntry1_)
	double fSlow0 = 0.0010000000000000009 * static_cast<double>(fHslider0);
	double fSlow1 = static_cast<double>(fEntry0);
	int iSlow2 = fSlow1 == 4.0;
	int iSlow3 = fSlow1 == 0.0;
	int iSlow4 = fSlow1 == 1.0;
	int iSlow5 = fSlow1 == 2.0;
	int iSlow6 = fSlow1 == 3.0;
	double fSlow7 = ((iSlow3) ? 0.5 : ((iSlow4) ? 1.0 : ((iSlow5) ? 0.6 : ((iSlow6) ? 0.9 : 1.5))));
	double fSlow8 = std::tan(fConst1 * ((iSlow3) ? 6e+03 : ((iSlow4) ? 1e+04 : ((iSlow5) ? 6e+03 : ((iSlow6) ? 5e+03 : 8e+03)))));
	double fSlow9 = 1.0 / fSlow8;
	double fSlow10 = (fSlow9 + 1.414213562373095) / fSlow8 + 1.0;
	double fSlow11 = 1.0 - 1.0 / mydsp_faustpower2_f(fSlow8);
	double fSlow12 = (fSlow9 + -1.414213562373095) / fSlow8 + 1.0;
	int iSlow13 = static_cast<int>(static_cast<double>(fCheckbox0));
	double fSlow14 = 0.0010000000000000009 * static_cast<double>(fHslider1);
	double fSlow15 = ((iSlow3) ? 0.067 : ((iSlow4) ? 0.05 : ((iSlow5) ? 0.047 : ((iSlow6) ? 0.026 : 0.05))));
	double fSlow16 = ((iSlow3) ? 8.0 : 1e+01) / fSlow15;
	double fSlow17 = 0.0010000000000000009 * static_cast<double>(fHslider2);
	double fSlow18 = ((iSlow5) ? 0.0008 : ((iSlow6) ? 0.001 : 0.0008));
	double fSlow19 = ((iSlow3) ? 0.0012 : ((iSlow4) ? 0.0008 : fSlow18));
	double fSlow20 = ((iSlow2) ? fSlow19 : ((iSlow13) ? ((iSlow3) ? 0.0012 : ((iSlow4) ? 0.001 : fSlow18)) : fSlow19));
	double fSlow21 = ((iSlow3) ? 0.0107 : ((iSlow4) ? 0.006 : ((iSlow5) ? 0.0072 : ((iSlow6) ? 0.007 : 0.006))));
	double fSlow22 = ((iSlow2) ? fSlow21 : ((iSlow13) ? ((iSlow3) ? 0.0107 : ((iSlow4) ? 0.01 : ((iSlow5) ? 0.0072 : ((iSlow6) ? 0.0112 : 0.006)))) : fSlow21)) - fSlow20;
	double fSlow23 = ((iSlow3) ? 0.5 : ((iSlow4) ? 0.84 : ((iSlow5) ? 0.5 : ((iSlow6) ? 0.8 : 0.84))));
	double fSlow24 = 0.0010000000000000009 * static_cast<double>(fHslider3);
	double fSlow25 = ((iSlow3) ? 2.5 : ((iSlow4) ? 1.5 : ((iSlow5) ? 1.5 : ((iSlow6) ? 1.8 : 1.5))));
	double fSlow26 = (fSlow9 + 0.7653668647301795) / fSlow8 + 1.0;
	double fSlow27 = (fSlow9 + -0.7653668647301795) / fSlow8 + 1.0;
	double fSlow28 = (fSlow9 + 1.8477590650225735) / fSlow8 + 1.0;
	double fSlow29 = (fSlow9 + -1.8477590650225735) / fSlow8 + 1.0;
	double fSlow30 = std::tan(fConst1 * ((iSlow3) ? 2e+03 : ((iSlow4) ? 2e+03 : ((iSlow5) ? 2e+03 : ((iSlow6) ? 6e+03 : 2e+03)))));
	double fSlow31 = 1.0 / fSlow30;
	double fSlow32 = (fSlow31 + 1.414213562373095) / fSlow30 + 1.0;
	double fSlow33 = mydsp_faustpower2_f(fSlow30);
	double fSlow34 = std::pow(1e+01, 0.05 * ((iSlow3) ? 0.0 : ((iSlow4) ? 0.0 : ((iSlow5) ? -6.0 : ((iSlow6) ? -8.0 : 0.0)))));
	double fSlow35 = 1.0 - 1.0 / fSlow33;
	double fSlow36 = (fSlow31 + -1.414213562373095) / fSlow30 + 1.0;
	double fSlow37 = std::tan(fConst1 * ((iSlow3) ? 5e+02 : ((iSlow4) ? 7e+02 : ((iSlow5) ? 2.5e+02 : ((iSlow6) ? 1.2e+03 : 8e+02)))));
	double fSlow38 = 1.0 / fSlow37;
	double fSlow39 = (fSlow38 + 1.414213562373095) / fSlow37 + 1.0;
	double fSlow40 = mydsp_faustpower2_f(fSlow37);
	double fSlow41 = 1.0 - 1.0 / fSlow40;
	double fSlow42 = (fSlow38 + -1.414213562373095) / fSlow37 + 1.0;
	double fSlow43 = std::pow(1e+01, 0.05 * ((iSlow3) ? 0.0 : ((iSlow4) ? 5.0 : ((iSlow5) ? 4.0 : ((iSlow6) ? 4.0 : 5.0)))));
	double fSlow44 = ((iSlow3) ? 0.5 : ((iSlow4) ? 0.63 : ((iSlow5) ? 0.32 : ((iSlow6) ? 0.45 : 0.63))));
	double fSlow45 = 0.0010000000000000009 * static_cast<double>(fHslider4);
	int iSlow46 = static_cast<int>(static_cast<double>(fEntry1) + 0.5);
	int iSlow47 = iSlow46 == 2;
	int iSlow48 = iSlow46 == 1;
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		fRec0[0] = fSlow0 + 0.999 * fRec0[1];
		double fTemp0 = std::pow(1e+01, 0.05 * fRec0[0]);
		fRec2[0] = fSlow14 + 0.999 * fRec2[1];
		fRec4[0] = fSlow17 + 0.999 * fRec4[1];
		int iTemp1 = iSlow2 & (fRec4[0] < 3.0);
		double fTemp2 = fRec3[1] + fConst2 * ((iSlow2) ? ((iTemp1) ? 0.0 : fSlow15 * std::pow(fSlow16, 0.14285714285714285 * std::max<double>(0.0, fRec4[0] + -3.0))) : fSlow15 * std::pow(fSlow16, 0.1 * fRec4[0]));
		fRec3[0] = fTemp2 - std::floor(fTemp2);
		double fTemp3 = (1.0 - std::fabs(2.0 * fRec3[0] + -1.0)) * (0.095 * fRec2[0] + 0.05);
		double fTemp4 = fConst0 * (fSlow20 + fSlow22 * ((iSlow2) ? ((iTemp1) ? std::min<double>(1.0, 0.3333333333333333 * fRec4[0]) : fTemp3) : ((iSlow13) ? 0.1 * fRec2[0] : fTemp3)));
		double fTemp5 = std::floor(fTemp4);
		fRec6[0] = fSlow24 + 0.999 * fRec6[1];
		double fTemp6 = static_cast<double>(input0[i0]) + static_cast<double>(input1[i0]);
		double fTemp7 = 0.5 * fTemp6;
		fRec7[0] = fTemp7 - fConst10 * (fConst8 * fRec7[2] + fConst6 * fRec7[1]);
		double fTemp8 = fRec7[2] + (fRec7[0] - 2.0 * fRec7[1]);
		fVec0[IOTA0 & 1023] = fTemp8;
		fRec5[IOTA0 & 4095] = fConst11 * fTemp8 + fSlow25 * tanh(fRec5[(IOTA0 - (std::min<int>(iConst3, std::max<int>(0, std::max<int>(1, static_cast<int>(std::round(fTemp4))) + -1)) + 1)) & 4095] / fSlow25) * ((iSlow2) ? fSlow23 : 0.1 * fRec6[0] * fSlow23);
		int iTemp9 = static_cast<int>(fTemp4);
		double fTemp10 = fRec5[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp9))) & 4095] * (fTemp5 + (1.0 - fTemp4));
		double fTemp11 = fRec5[IOTA0 & 4095];
		double fTemp12 = (fTemp4 - fTemp5) * fRec5[(IOTA0 - std::min<int>(iConst3, std::max<int>(0, iTemp9 + 1))) & 4095];
		double fTemp13 = fTemp12 + fTemp11 + fTemp10;
		fRec1[0] = fTemp13 - (fRec1[2] * fSlow12 + 2.0 * fRec1[1] * fSlow11) / fSlow10;
		fRec9[0] = fTemp13 - (fRec9[2] * fSlow29 + 2.0 * fSlow11 * fRec9[1]) / fSlow28;
		fRec8[0] = (fRec9[2] + fRec9[0] + 2.0 * fRec9[1]) / fSlow28 - (fRec8[2] * fSlow27 + 2.0 * fSlow11 * fRec8[1]) / fSlow26;
		double fTemp14 = ((iSlow6) ? (fRec8[2] + fRec8[0] + 2.0 * fRec8[1]) / fSlow26 : (fRec1[2] + fRec1[0] + 2.0 * fRec1[1]) / fSlow10);
		fRec11[0] = fTemp14 - (fRec11[2] * fSlow42 + 2.0 * fRec11[1] * fSlow41) / fSlow39;
		double fTemp15 = 2.0 * fRec11[1];
		fRec10[0] = ((fRec11[2] + fRec11[0] + fTemp15) * fSlow43 + (fRec11[2] + (fRec11[0] - fTemp15)) / fSlow40) / fSlow39 - (fRec10[2] * fSlow36 + 2.0 * fRec10[1] * fSlow35) / fSlow32;
		double fTemp16 = 2.0 * fRec10[1];
		double fTemp17 = tanh(fSlow44 * ((iSlow3) ? (fRec10[2] + fRec10[0] + fTemp16 + (fRec10[2] + (fRec10[0] - fTemp16)) * fSlow34 / fSlow33) / fSlow32 : fTemp14) / fSlow7);
		fRec12[0] = fSlow45 + 0.999 * fRec12[1];
		double fTemp18 = fRec12[0] * fSlow7;
		double fTemp19 = 0.5 * fTemp6 * (1.0 - 0.01 * fRec12[0]);
		double fTemp20 = fConst0 * (0.004 * (1.0 - std::fabs(2.0 * (fRec3[0] + (0.25 - std::floor(fRec3[0] + 0.25))) + -1.0)) + 0.001);
		int iTemp21 = static_cast<int>(fTemp20);
		double fTemp22 = std::floor(fTemp20);
		fRec13[0] = fConst11 * (fVec0[(IOTA0 - std::min<int>(iConst18, std::max<int>(0, iTemp21))) & 1023] * (fTemp22 + (1.0 - fTemp20)) + (fTemp20 - fTemp22) * fVec0[(IOTA0 - std::min<int>(iConst18, std::max<int>(0, iTemp21 + 1))) & 1023]) - fConst17 * (fConst15 * fRec13[2] + fConst13 * fRec13[1]);
		double fTemp23 = fConst19 * fRec12[0] * (fRec13[2] + fRec13[0] + 2.0 * fRec13[1]);
		double fTemp24 = ((iSlow2) ? fSlow7 * tanh((fTemp7 + 0.1 * fRec6[0] * (fSlow7 * fTemp17 - fTemp7) + fTemp23) / fSlow7) : fTemp19 + 0.01 * fTemp18 * fTemp17);
		output0[i0] = static_cast<FAUSTFLOAT>(fTemp24 * fTemp0);
		double fTemp25 = fTemp10 + fTemp12;
		fRec14[0] = fTemp11 - (fTemp25 + (fSlow12 * fRec14[2] + 2.0 * fSlow11 * fRec14[1]) / fSlow10);
		fRec16[0] = fTemp11 - (fTemp25 + (fSlow29 * fRec16[2] + 2.0 * fSlow11 * fRec16[1]) / fSlow28);
		fRec15[0] = (fRec16[2] + fRec16[0] + 2.0 * fRec16[1]) / fSlow28 - (fSlow27 * fRec15[2] + 2.0 * fSlow11 * fRec15[1]) / fSlow26;
		double fTemp26 = ((iSlow6) ? (fRec15[2] + fRec15[0] + 2.0 * fRec15[1]) / fSlow26 : (fRec14[2] + fRec14[0] + 2.0 * fRec14[1]) / fSlow10);
		fRec18[0] = fTemp26 - (fSlow42 * fRec18[2] + 2.0 * fSlow41 * fRec18[1]) / fSlow39;
		double fTemp27 = 2.0 * fRec18[1];
		fRec17[0] = (fSlow43 * (fRec18[2] + fRec18[0] + fTemp27) + (fRec18[2] + (fRec18[0] - fTemp27)) / fSlow40) / fSlow39 - (fSlow36 * fRec17[2] + 2.0 * fSlow35 * fRec17[1]) / fSlow32;
		double fTemp28 = 2.0 * fRec17[1];
		double fTemp29 = tanh(fSlow44 * ((iSlow3) ? (fRec17[2] + fRec17[0] + fTemp28 + fSlow34 * (fRec17[2] + (fRec17[0] - fTemp28)) / fSlow33) / fSlow32 : fTemp26) / fSlow7);
		output1[i0] = static_cast<FAUSTFLOAT>(fTemp0 * ((iSlow47) ? ((iSlow2) ? fSlow7 * tanh((fTemp7 + 0.1 * fRec6[0] * (fSlow7 * fTemp29 - fTemp7) - fTemp23) / fSlow7) : fTemp19 + 0.01 * fTemp18 * fTemp29) : ((iSlow48) ? -fTemp7 : fTemp24)));
		fRec0[1] = fRec0[0];
		fRec2[1] = fRec2[0];
		fRec4[1] = fRec4[0];
		fRec3[1] = fRec3[0];
		fRec6[1] = fRec6[0];
		IOTA0 = IOTA0 + 1;
		fRec7[2] = fRec7[1];
		fRec7[1] = fRec7[0];
		fRec1[2] = fRec1[1];
		fRec1[1] = fRec1[0];
		fRec9[2] = fRec9[1];
		fRec9[1] = fRec9[0];
		fRec8[2] = fRec8[1];
		fRec8[1] = fRec8[0];
		fRec11[2] = fRec11[1];
		fRec11[1] = fRec11[0];
		fRec10[2] = fRec10[1];
		fRec10[1] = fRec10[0];
		fRec12[1] = fRec12[0];
		fRec13[2] = fRec13[1];
		fRec13[1] = fRec13[0];
		fRec14[2] = fRec14[1];
		fRec14[1] = fRec14[0];
		fRec16[2] = fRec16[1];
		fRec16[1] = fRec16[0];
		fRec15[2] = fRec15[1];
		fRec15[1] = fRec15[0];
		fRec18[2] = fRec18[1];
		fRec18[1] = fRec18[0];
		fRec17[2] = fRec17[1];
		fRec17[1] = fRec17[0];
	}
#undef fHslider0
#undef fEntry0
#undef fCheckbox0
#undef fHslider1
#undef fHslider2
#undef fHslider3
#undef fHslider4
#undef fEntry1
}

void __rt_func Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *input1, FAUSTFLOAT *output0, FAUSTFLOAT *output1, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, input1, output0, output1);
}


void Dsp::connect(uint32_t port,void* data)
{
	switch ((PortIndex)port)
	{
	case MATRIX: 
		fCheckbox0_ = (float*)data; // , 0.0, 0.0, 1.0, 1.0 
		break;
	case COLOR: 
		fHslider3_ = (float*)data; // , 6.0, 0.0, 1e+01, 0.1 
		break;
	case MIX: 
		fHslider4_ = (float*)data; // , 1e+02, 0.0, 1e+02, 1.0 
		break;
	case RANGE: 
		fHslider1_ = (float*)data; // , 9.2, 0.0, 1e+01, 0.1 
		break;
	case RATE: 
		fHslider2_ = (float*)data; // , 1.0, 0.0, 1e+01, 0.1 
		break;
	case VOLUME: 
		fHslider0_ = (float*)data; // , 0.0, -18.0, 12.0, 0.1 
		break;
	case MODEL: 
		fEntry0_ = (float*)data; // , 0.0, 0.0, 4.0, 1.0 
		break;
	case STEREO: 
		fEntry1_ = (float*)data; // , 0.0, 0.0, 2.0, 1.0 
		break;
	default:
		break;
	}
}

void Dsp::connect_static(uint32_t port,void* data, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->connect(port, data);
}


PluginLV2 *plugin() {
	return new Dsp();
}

void Dsp::del_instance(PluginLV2 *p)
{
	delete static_cast<Dsp*>(p);
}

/*
typedef enum
{
   COLOR, 
   MATRIX, 
   MIX, 
   MODEL, 
   RANGE, 
   RATE, 
   STEREO, 
   VOLUME, 
} PortIndex;
*/

} // end namespace eclecticmistress
