extends RefCounted
class_name VantorSoundBank

## Generates crisp 16-bit PCM military SFX at runtime (zero external audio assets needed).

var sfx_cannon: AudioStreamWAV
var sfx_rocket: AudioStreamWAV
var sfx_gun: AudioStreamWAV
var sfx_explosion: AudioStreamWAV
var sfx_click: AudioStreamWAV
var sfx_order: AudioStreamWAV

func _init() -> void:
	sfx_cannon = _make_cannon()
	sfx_rocket = _make_rocket()
	sfx_gun = _make_gun()
	sfx_explosion = _make_explosion()
	sfx_click = _make_tone(640.0, 420.0, 0.055, 0.30)
	sfx_order = _make_tone(520.0, 880.0, 0.095, 0.25)

func _build_wav(samples: PackedByteArray, rate: int = 22050) -> AudioStreamWAV:
	var w := AudioStreamWAV.new()
	w.format = AudioStreamWAV.FORMAT_16_BITS
	w.mix_rate = rate
	w.stereo = false
	w.data = samples
	return w

func _put_s16(buf: PackedByteArray, idx: int, val: float) -> void:
	var iv: int = clampi(int(val * 32767.0), -32767, 32767)
	buf.encode_s16(idx * 2, iv)

func _make_cannon() -> AudioStreamWAV:
	var rate := 22050
	var count := int(rate * 0.42)
	var buf := PackedByteArray()
	buf.resize(count * 2)
	var rng := RandomNumberGenerator.new()
	rng.seed = 101
	var phase := 0.0
	for i in range(count):
		var t := float(i) / float(rate)
		var env := exp(-t * 9.5)
		var freq := 135.0 * exp(-t * 7.2) + 38.0
		phase += TAU * freq / float(rate)
		var punch := sin(phase) * 0.72
		var crack := rng.randf_range(-1.0, 1.0) * exp(-t * 22.0) * 0.55
		var body := rng.randf_range(-1.0, 1.0) * env * 0.22
		_put_s16(buf, i, clampf((punch * env + crack + body) * 0.85, -1.0, 1.0))
	return _build_wav(buf, rate)

func _make_rocket() -> AudioStreamWAV:
	var rate := 22050
	var count := int(rate * 0.34)
	var buf := PackedByteArray()
	buf.resize(count * 2)
	var rng := RandomNumberGenerator.new()
	rng.seed = 202
	var lp := 0.0
	for i in range(count):
		var t := float(i) / float(rate)
		var env := sin(clampf(t / 0.04, 0.0, 1.0) * PI * 0.5) * exp(-t * 6.0)
		var raw := rng.randf_range(-1.0, 1.0)
		lp = lerpf(lp, raw, 0.18 + t * 0.5)
		_put_s16(buf, i, lp * env * 0.9)
	return _build_wav(buf, rate)

func _make_gun() -> AudioStreamWAV:
	var rate := 22050
	var count := int(rate * 0.085)
	var buf := PackedByteArray()
	buf.resize(count * 2)
	var rng := RandomNumberGenerator.new()
	rng.seed = 303
	for i in range(count):
		var t := float(i) / float(rate)
		var env := exp(-t * 48.0)
		var sig := rng.randf_range(-1.0, 1.0) * 0.7 + sin(TAU * 280.0 * t) * 0.3
		_put_s16(buf, i, sig * env * 0.65)
	return _build_wav(buf, rate)

func _make_explosion() -> AudioStreamWAV:
	var rate := 22050
	var count := int(rate * 0.68)
	var buf := PackedByteArray()
	buf.resize(count * 2)
	var rng := RandomNumberGenerator.new()
	rng.seed = 404
	var lp := 0.0
	var phase := 0.0
	for i in range(count):
		var t := float(i) / float(rate)
		var env := exp(-t * 4.8)
		var freq := 82.0 * exp(-t * 3.5) + 28.0
		phase += TAU * freq / float(rate)
		var raw := rng.randf_range(-1.0, 1.0)
		lp = lerpf(lp, raw, 0.14)
		var sub := sin(phase) * 0.65
		_put_s16(buf, i, clampf((sub + lp * 0.95) * env * 0.88, -1.0, 1.0))
	return _build_wav(buf, rate)

func _make_tone(f0: float, f1: float, dur: float, amp: float) -> AudioStreamWAV:
	var rate := 22050
	var count := int(rate * dur)
	var buf := PackedByteArray()
	buf.resize(count * 2)
	var phase := 0.0
	for i in range(count):
		var t := float(i) / float(rate)
		var u := t / dur
		var freq := lerpf(f0, f1, u)
		phase += TAU * freq / float(rate)
		var env := sin(u * PI)
		_put_s16(buf, i, sin(phase) * env * amp)
	return _build_wav(buf, rate)
