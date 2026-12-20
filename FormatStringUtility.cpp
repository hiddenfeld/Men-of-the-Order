#include <string>

inline std::string formForcedCropStr2(const float& _float) {
	if ((float)(int)_float == _float)
		return std::to_string((int)_float);
	if ((float)(int)(_float * 10.0f) == _float * 10.0f)
		return std::to_string((int)(_float * 10.0f) / 10) + "." + std::to_string(std::abs((int)(_float * 10.0f)) % 10);
	return std::to_string((int)(_float * 100.0f) / 100) + "." + std::to_string(std::abs((int)(_float * 100.0f)) % 100);
};

inline std::string formCropStr(const float& _float) {
	if ((float)(int)_float == _float) 
		return std::to_string((int)_float);
	if ((float)(int)(_float * 10.0f) == _float * 10.0f)
		return std::to_string((int)(_float * 10.0f) / 10) + "." + std::to_string(std::abs((int)(_float * 10.0f)) % 10);
	if ((float)(int)(_float * 100.0f) == _float * 100.0f)
		return std::to_string((int)(_float * 100.0f) / 100) + "." + std::to_string(std::abs((int)(_float * 100.0f)) % 100);
	return std::to_string(_float);
};

inline std::string formForcedCropStr(const float& _float) {
	std::string string{formForcedCropStr2(_float)};
	if (   _float < 0.0f
		&& string.substr(0,0) != "-")
		return "-" + string;
	return string;
};