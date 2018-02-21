#include "XFXReverb.hpp"
#include "types.h"
#include "properties.h"
#include "tan.h"
#include "simd.h"
#include "circular.h"
#include "resample.h"
#include "reverb.h"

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

	XFXReverbModule() : Module(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS) {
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
	
	void step() override;
};


void XFXReverbModule::step() {
	int system_sample_rate = engineGetSampleRate();

	properties->fx_reverb_enable = params[ENABLE_PARAM].value > 0;

	properties->fx_reverb_low_time_with_mod = params[LOW_TIME_PARAM].value;
	properties->fx_reverb_low_time_with_mod += 0.1*inputs[LOW_TIME_INPUT].value;
	properties->fx_reverb_low_time_with_mod = clamp(properties->fx_reverb_low_time_with_mod, 0.0, 1.0);

	properties->fx_reverb_mid_time_with_mod = params[MID_TIME_PARAM].value;
	properties->fx_reverb_mid_time_with_mod += 0.1*inputs[MID_TIME_INPUT].value;
	properties->fx_reverb_mid_time_with_mod = clamp(properties->fx_reverb_mid_time_with_mod, 0.0, 1.0);

	properties->fx_reverb_crossover_with_mod = params[CROSSOVER_PARAM].value;
	properties->fx_reverb_crossover_with_mod = clamp(properties->fx_reverb_crossover_with_mod, 0.0, 1.0);

	properties->fx_reverb_damping_with_mod = params[DAMPING_PARAM].value;
	properties->fx_reverb_damping_with_mod += 0.1*inputs[DAMPING_INPUT].value;
	properties->fx_reverb_damping_with_mod = clamp(properties->fx_reverb_damping_with_mod, 0.0, 1.0);

	properties->fx_reverb_delay_with_mod = params[DELAY_PARAM].value;
	properties->fx_reverb_delay_with_mod += 0.1*inputs[DELAY_INPUT].value;
	properties->fx_reverb_delay_with_mod = clamp(properties->fx_reverb_delay_with_mod, 0.0, 1.0);

	properties->fx_reverb_mod_amt_with_mod = params[MOD_AMOUNT_PARAM].value;
	properties->fx_reverb_mod_amt_with_mod = clamp(properties->fx_reverb_mod_amt_with_mod, 0.0, 1.0);

	properties->fx_reverb_mod_rate_with_mod = params[MOD_RATE_PARAM].value;
	properties->fx_reverb_mod_rate_with_mod = clamp(properties->fx_reverb_mod_rate_with_mod, 0.0, 1.0);

	properties->fx_reverb_mix_with_mod = params[MIX_PARAM].value;
	properties->fx_reverb_mix_with_mod += 0.1*inputs[MIX_INPUT].value;
	properties->fx_reverb_mix_with_mod = clamp(properties->fx_reverb_mix_with_mod, 0.0, 1.0);

	double rho = (double)system_sample_rate/INTERNAL_SAMPLE_RATE;
	float4x32 input_vec = zeros;
	input_vec[0] = inputs[IN1_INPUT].value;
	input_vec[1] = inputs[IN2_INPUT].value;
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
	outputs[OUT1_OUTPUT].value = sample[0];
	outputs[OUT2_OUTPUT].value = sample[1];
}

struct XFXReverbLargeKnob : SVGKnob {
    XFXReverbLargeKnob() {
        box.size = Vec(54, 54);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSVG(SVG::load(assetPlugin(plugin, "res/XFXReverbLargeKnob.svg")));
    }
};

struct XFXReverbMediumKnob : SVGKnob {
    XFXReverbMediumKnob() {
        box.size = Vec(42, 42);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSVG(SVG::load(assetPlugin(plugin, "res/XFXReverbMediumKnob.svg")));
    }
};

struct XFXReverbSmallKnob : SVGKnob {
    XFXReverbSmallKnob() {
        box.size = Vec(36, 36);
        minAngle = -0.75*M_PI;
        maxAngle = 0.75*M_PI;
        setSVG(SVG::load(assetPlugin(plugin, "res/XFXReverbSmallKnob.svg")));
    }
};

struct XFXReverbPort : SVGPort {
	XFXReverbPort() {
		background->svg = SVG::load(assetPlugin(plugin, "res/XFXReverbPort.svg"));
		background->wrap();
		box.size = background->box.size;
	}
};

struct XFXReverbSwitch : SVGSwitch, ToggleSwitch {
	XFXReverbSwitch() {
		addFrame(SVG::load(assetPlugin(plugin, "res/XFXReverbSwitch0.svg")));
		addFrame(SVG::load(assetPlugin(plugin, "res/XFXReverbSwitch1.svg")));
	}
};

struct XFXReverbModuleWidget : ModuleWidget {
	XFXReverbModuleWidget(XFXReverbModule *module) : ModuleWidget(module) {
		box.size = Vec(14*RACK_GRID_WIDTH, RACK_GRID_HEIGHT);

		{
			SVGPanel *panel = new SVGPanel();
			panel->box.size = box.size;
			panel->setBackground(SVG::load(assetPlugin(plugin, "res/XFXReverbPanel.svg")));
			addChild(panel);
		}

		addChild(Widget::create<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
		addChild(Widget::create<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		addChild(Widget::create<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(Widget::create<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		addParam(ParamWidget::create<XFXReverbSwitch>(Vec(170.8 - 13.34/2, 48), module, XFXReverbModule::ENABLE_PARAM, 0.0, 1.0, 1.0));

		addParam(ParamWidget::create<XFXReverbMediumKnob>(Vec(60.0 - 39.74/2, 88.4 - 39.74/2), module, XFXReverbModule::MID_TIME_PARAM, 0.0, 1.0, 0.4));
		addParam(ParamWidget::create<XFXReverbMediumKnob>(Vec(60.0 - 39.74/2, 141.8 - 39.74/2), module, XFXReverbModule::LOW_TIME_PARAM, 0.0, 1.0, 0.4));

		addParam(ParamWidget::create<XFXReverbSmallKnob>(Vec(60.0 - 33.44/2, 198.5 - 33.44/2), module, XFXReverbModule::DAMPING_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXReverbSmallKnob>(Vec(60.0 - 33.44/2, 265.7 - 33.44/2), module, XFXReverbModule::DELAY_PARAM, 0.0, 1.0, 0.25));

		addParam(ParamWidget::create<XFXReverbMediumKnob>(Vec(172.1 - 39.74/2, 113.6 - 39.74/2), module, XFXReverbModule::CROSSOVER_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXReverbSmallKnob>(Vec(172.1 - 33.44/2, 198.5 - 33.44/2), module, XFXReverbModule::MOD_RATE_PARAM, 0.0, 1.0, 0.5));
		addParam(ParamWidget::create<XFXReverbSmallKnob>(Vec(172.1 - 33.44/2, 265.7 - 33.44/2), module, XFXReverbModule::MOD_AMOUNT_PARAM, 0.0, 1.0, 0.25));

		addParam(ParamWidget::create<XFXReverbLargeKnob>(Vec(115.0 - 50.14/2, 224.6 - 50.14/2), module, XFXReverbModule::MIX_PARAM, 0.0, 1.0, 0.25));

		addInput(Port::create<XFXReverbPort>(Vec(24.8 - 11.635, 88.4 - 10.08),Port::INPUT,  module, XFXReverbModule::MID_TIME_INPUT));
		addInput(Port::create<XFXReverbPort>(Vec(24.8 - 11.635, 141.8 - 10.08), Port::INPUT, module, XFXReverbModule::LOW_TIME_INPUT));
		addInput(Port::create<XFXReverbPort>(Vec(24.8 - 11.635, 198.5 - 10.08), Port::INPUT, module, XFXReverbModule::DAMPING_INPUT));
		addInput(Port::create<XFXReverbPort>(Vec(24.8 - 11.635, 265.7 - 10.08), Port::INPUT, module, XFXReverbModule::DELAY_INPUT));

		addInput(Port::create<XFXReverbPort>(Vec(115.0 - 11.635, 268.3 - 10.08), Port::INPUT, module, XFXReverbModule::MIX_INPUT));

		addInput(Port::create<XFXReverbPort>(Vec(33.5 - 11.635, 320.6 - 10.08), Port::INPUT, module, XFXReverbModule::IN1_INPUT));
		addInput(Port::create<XFXReverbPort>(Vec(61.5 - 11.635, 320.6 - 10.08), Port::INPUT, module, XFXReverbModule::IN2_INPUT));

		addOutput(Port::create<XFXReverbPort>(Vec(145.5 - 11.635, 320.6 - 10.08), Port::OUTPUT, module, XFXReverbModule::OUT1_OUTPUT));
		addOutput(Port::create<XFXReverbPort>(Vec(173.8 - 11.635, 320.6 - 10.08), Port::OUTPUT, module, XFXReverbModule::OUT2_OUTPUT));
	}
};

Model *modelXFXReverbModule = Model::create<XFXReverbModule, XFXReverbModuleWidget>("Blamsoft", "Blamsoft-XFXReverb", "XFX Reverb", EFFECT_TAG, REVERB_TAG);
