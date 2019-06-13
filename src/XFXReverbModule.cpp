#include "XFXReverb.hpp"
#include "types.h"
#include "properties.h"
#include "tan.h"
#include "simd.h"
#include "circular.h"
#include "resample.h"
#include "reverb.h"

struct EnableParamQuantity : ParamQuantity {
	std::string getDisplayValueString() override {
		if (!module) return Quantity::getDisplayValueString();
		float v = getDisplayValue();
		if (v == 0.f) return string::f("Off");
		if (v == 1.f) return string::f("On");
		return string::f("getDisplayValueString() error");
	}
};

struct LowTimeParamQuantity : ParamQuantity {
	float getDisplayValue() override {
		if (!module) return Quantity::getDisplayValue();
		return 0.5f*powf(2, 6*getSmoothValue());
	}

	void setDisplayValue(float displayValue) override {
		if (!module) return;
		float v = (log10(displayValue/0.5f)/log10(2.f))/6.f;
		setValue(v);
	}
};

struct MidTimeParamQuantity : ParamQuantity {
	float getDisplayValue() override {
		if (!module) return Quantity::getDisplayValue();
		return 0.5f*powf(2, 6*getSmoothValue());
	}

	void setDisplayValue(float displayValue) override {
		if (!module) return;
		float v = (log10(displayValue/0.5f)/log10(2.f))/6.f;
		setValue(v);
	}
};

struct CrossoverParamQuantity : ParamQuantity {
	float getDisplayValue() override {
		if (!module) return Quantity::getDisplayValue();
		return 50.f*powf(10, 0 + 1.301029995663981f*getSmoothValue());
	}

	void setDisplayValue(float displayValue) override {
		if (!module) return;
		float v = (log10(displayValue/50.f) - 0)/1.301029995663981f;
		setValue(v);
	}
};

struct DampingParamQuantity : ParamQuantity {
	float getDisplayValue() override {
		if (!module) return Quantity::getDisplayValue();
		return 1.5f*powf(10, 0 + 1.166331421766525f*getSmoothValue());
	}

	void setDisplayValue(float displayValue) override {
		if (!module) return;
		float v = (log10(displayValue/1.5f) - 0)/1.166331421766525f;
		setValue(v);
	}
};

struct ModRateParamQuantity : ParamQuantity {
	float getDisplayValue() override {
		if (!module) return Quantity::getDisplayValue();
		return 5.f*powf(10, -1 + 1.602059991327963f*getSmoothValue());
	}

	void setDisplayValue(float displayValue) override {
		if (!module) return;
		float v = (log10(displayValue/5.f) - -1)/1.602059991327963f;
		setValue(v);
	}
};

struct XFXReverbModule : Module {
	enum ParamIds {
		ENABLE_PARAM,
		LOW_TIME_PARAM,
		MID_TIME_PARAM,
		CROSSOVER_PARAM,
		DAMPING_PARAM,
		DELAY_PARAM,
		MOD_AMOUNT_PARAM,
		MOD_RATE_PARAM,
		MIX_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		LOW_TIME_INPUT,
		MID_TIME_INPUT,
		DAMPING_INPUT,
		DELAY_INPUT,
		MIX_INPUT,
		IN1_INPUT,
		IN2_INPUT,
		NUM_INPUTS
	};
	enum OutputIds {
		OUT1_OUTPUT,
		OUT2_OUTPUT,
		NUM_OUTPUTS
	};
	enum LightIds {
		NUM_LIGHTS
	};

	data_t *properties;
	reverb_t *reverb;
	circular_buffer_t *in_samples;
	circular_buffer_t *internal_samples;
	circular_buffer_t *effect_samples;
	circular_buffer_t *out_samples;
	resample_t *resampler;

	XFXReverbModule() {
		config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS);

		// min, max, default, name, units, base, mult, offset
		configParam<EnableParamQuantity>(ENABLE_PARAM, 0.f, 1.f, 1.f, "Enable");
		configParam<LowTimeParamQuantity>(LOW_TIME_PARAM, 0.f, 1.f, 0.4f, "Low Time", " s", 2.f, 0.5f, 0.f);
		configParam<MidTimeParamQuantity>(MID_TIME_PARAM, 0.f, 1.f, 0.4f, "Mid Time", " s", 2.f, 0.5f, 0.f);
		configParam<DampingParamQuantity>(DAMPING_PARAM, 0.f, 1.f, 0.5f, "Damping", " kHz", 10.f, 1.5f, 0.f);
		configParam(DELAY_PARAM, 0.f, 1.f, 0.25f, "Delay", " ms", 0.f, 250.f, 0.f);
		configParam<CrossoverParamQuantity>(CROSSOVER_PARAM, 0.f, 1.f, 0.5f, "Crossover", " Hz", 10.f, 50.f, 0.f);
		configParam<ModRateParamQuantity>(MOD_RATE_PARAM, 0.f, 1.f, 0.5f, "Mod Rate", " Hz", 10.f, 5.f, 0.f);
		configParam(MOD_AMOUNT_PARAM, 0.f, 1.f, 0.25f, "Mod Amount", "%", 0.f, 100.f, 0.f);
		configParam(MIX_PARAM, 0.f, 1.f, 0.25f, "Mix", "%", 0.f, 100.f, 0.f);

		properties = new data_t();
		reverb = new reverb_t(properties);
		in_samples = new circular_buffer_t();
		internal_samples = new circular_buffer_t();
		effect_samples = new circular_buffer_t();
		out_samples = new circular_buffer_t();
		resampler = new resample_t();
	}

	~XFXReverbModule() {
		delete properties;
		delete reverb;
		delete in_samples;
		delete internal_samples;
		delete effect_samples;
		delete out_samples;
		delete resampler;
	}
	
	void process(const ProcessArgs &args) override;
};


void XFXReverbModule::process(const ProcessArgs &args) {
	int system_sample_rate = args.sampleRate;

	properties->fx_reverb_enable = params[ENABLE_PARAM].getValue() > 0;

	properties->fx_reverb_low_time_with_mod = params[LOW_TIME_PARAM].getValue();
	properties->fx_reverb_low_time_with_mod += 0.1*inputs[LOW_TIME_INPUT].getVoltage();
	properties->fx_reverb_low_time_with_mod = clamp(properties->fx_reverb_low_time_with_mod, 0.0, 1.0);

	properties->fx_reverb_mid_time_with_mod = params[MID_TIME_PARAM].getValue();
	properties->fx_reverb_mid_time_with_mod += 0.1*inputs[MID_TIME_INPUT].getVoltage();
	properties->fx_reverb_mid_time_with_mod = clamp(properties->fx_reverb_mid_time_with_mod, 0.0, 1.0);

	properties->fx_reverb_crossover_with_mod = params[CROSSOVER_PARAM].getValue();
	properties->fx_reverb_crossover_with_mod = clamp(properties->fx_reverb_crossover_with_mod, 0.0, 1.0);

	properties->fx_reverb_damping_with_mod = params[DAMPING_PARAM].getValue();
	properties->fx_reverb_damping_with_mod += 0.1*inputs[DAMPING_INPUT].getVoltage();
	properties->fx_reverb_damping_with_mod = clamp(properties->fx_reverb_damping_with_mod, 0.0, 1.0);

	properties->fx_reverb_delay_with_mod = params[DELAY_PARAM].getValue();
	properties->fx_reverb_delay_with_mod += 0.1*inputs[DELAY_INPUT].getVoltage();
	properties->fx_reverb_delay_with_mod = clamp(properties->fx_reverb_delay_with_mod, 0.0, 1.0);

	properties->fx_reverb_mod_amt_with_mod = params[MOD_AMOUNT_PARAM].getValue();
	properties->fx_reverb_mod_amt_with_mod = clamp(properties->fx_reverb_mod_amt_with_mod, 0.0, 1.0);

	properties->fx_reverb_mod_rate_with_mod = params[MOD_RATE_PARAM].getValue();
	properties->fx_reverb_mod_rate_with_mod = clamp(properties->fx_reverb_mod_rate_with_mod, 0.0, 1.0);

	properties->fx_reverb_mix_with_mod = params[MIX_PARAM].getValue();
	properties->fx_reverb_mix_with_mod += 0.1*inputs[MIX_INPUT].getVoltage();
	properties->fx_reverb_mix_with_mod = clamp(properties->fx_reverb_mix_with_mod, 0.0, 1.0);

	double rho = (double)system_sample_rate/INTERNAL_SAMPLE_RATE;
	float4x32 input_vec = zeros;
	input_vec[0] = inputs[IN1_INPUT].getVoltage();
	input_vec[1] = inputs[IN2_INPUT].getVoltage();
	in_samples->pushSample(input_vec);
	resampler->ccrma(in_samples, internal_samples, 1.0/rho, true);
	while (out_samples->offset() < 1) {
		properties->tick(1);
		float4x32 effect_vec = reverb->tick(properties->fx_reverb_enable, internal_samples->popSample());
		if (system_sample_rate != INTERNAL_SAMPLE_RATE) {
            effect_samples->pushSample(effect_vec);
            resampler->ccrma(effect_samples, out_samples, rho, true);
        }
        else {
            out_samples->pushSample(effect_vec);
        }
	}
	float4x32 sample = out_samples->popSample();
	outputs[OUT1_OUTPUT].setVoltage(sample[0]);
	outputs[OUT2_OUTPUT].setVoltage(sample[1]);
}

struct XFXReverbLargeKnob : SvgKnob {
    XFXReverbLargeKnob() {
        box.size = Vec(54, 54);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXReverbLargeKnob.svg")));
    }
};

struct XFXReverbMediumKnob : SvgKnob {
    XFXReverbMediumKnob() {
        box.size = Vec(42, 42);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXReverbMediumKnob.svg")));
    }
};

struct XFXReverbSmallKnob : SvgKnob {
    XFXReverbSmallKnob() {
        box.size = Vec(36, 36);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXReverbSmallKnob.svg")));
    }
};

struct XFXReverbPort : SvgPort {
	XFXReverbPort() {
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXReverbPort.svg")));
	}
};

struct XFXReverbSwitch : SvgSwitch {
	XFXReverbSwitch() {
		addFrame(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXReverbSwitch0.svg")));
		addFrame(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXReverbSwitch1.svg")));
	}
};

struct XFXReverbModuleWidget : ModuleWidget {
	XFXReverbModuleWidget(XFXReverbModule *module) {
		setModule(module);
		setPanel(APP->window->loadSvg(asset::plugin(pluginInstance, "res/XFXReverbPanel.svg")));

		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		addParam(createParam<XFXReverbSwitch>(Vec(170.8 - 13.34/2, 48), module, XFXReverbModule::ENABLE_PARAM));

		addParam(createParam<XFXReverbMediumKnob>(Vec(60.0 - 39.74/2, 88.4 - 39.74/2), module, XFXReverbModule::MID_TIME_PARAM));
		addParam(createParam<XFXReverbMediumKnob>(Vec(60.0 - 39.74/2, 141.8 - 39.74/2), module, XFXReverbModule::LOW_TIME_PARAM));

		addParam(createParam<XFXReverbSmallKnob>(Vec(60.0 - 33.44/2, 198.5 - 33.44/2), module, XFXReverbModule::DAMPING_PARAM));
		addParam(createParam<XFXReverbSmallKnob>(Vec(60.0 - 33.44/2, 265.7 - 33.44/2), module, XFXReverbModule::DELAY_PARAM));

		addParam(createParam<XFXReverbMediumKnob>(Vec(172.1 - 39.74/2, 113.6 - 39.74/2), module, XFXReverbModule::CROSSOVER_PARAM));
		addParam(createParam<XFXReverbSmallKnob>(Vec(172.1 - 33.44/2, 198.5 - 33.44/2), module, XFXReverbModule::MOD_RATE_PARAM));
		addParam(createParam<XFXReverbSmallKnob>(Vec(172.1 - 33.44/2, 265.7 - 33.44/2), module, XFXReverbModule::MOD_AMOUNT_PARAM));

		addParam(createParam<XFXReverbLargeKnob>(Vec(115.0 - 50.14/2, 224.6 - 50.14/2), module, XFXReverbModule::MIX_PARAM));

		addInput(createInput<XFXReverbPort>(Vec(24.8 - 11.635, 88.4 - 10.08), module, XFXReverbModule::MID_TIME_INPUT));
		addInput(createInput<XFXReverbPort>(Vec(24.8 - 11.635, 141.8 - 10.08), module, XFXReverbModule::LOW_TIME_INPUT));
		addInput(createInput<XFXReverbPort>(Vec(24.8 - 11.635, 198.5 - 10.08), module, XFXReverbModule::DAMPING_INPUT));
		addInput(createInput<XFXReverbPort>(Vec(24.8 - 11.635, 265.7 - 10.08), module, XFXReverbModule::DELAY_INPUT));

		addInput(createInput<XFXReverbPort>(Vec(115.0 - 11.635, 268.3 - 10.08), module, XFXReverbModule::MIX_INPUT));

		addInput(createInput<XFXReverbPort>(Vec(33.5 - 11.635, 320.6 - 10.08), module, XFXReverbModule::IN1_INPUT));
		addInput(createInput<XFXReverbPort>(Vec(61.5 - 11.635, 320.6 - 10.08), module, XFXReverbModule::IN2_INPUT));

		addOutput(createOutput<XFXReverbPort>(Vec(145.5 - 11.635, 320.6 - 10.08), module, XFXReverbModule::OUT1_OUTPUT));
		addOutput(createOutput<XFXReverbPort>(Vec(173.8 - 11.635, 320.6 - 10.08), module, XFXReverbModule::OUT2_OUTPUT));
	}
};

Model *modelXFXReverbModule = createModel<XFXReverbModule, XFXReverbModuleWidget>("Blamsoft-XFXReverb");
