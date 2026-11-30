#include <string>

inline std::string formatToStringWithoutTralingZeroesOrDecimals(const float& _float) {
	if ((float)(int)_float == _float)
		return std::to_string((int)_float);
	if ((float)(int)(_float * 10.0f) == _float * 10.0f)
		return std::to_string((int)(_float * 10.0f) / 10) + "." + std::to_string((int)(_float * 10.0f) % 10);
	return std::to_string(_float);
};