#include "CreditoCuotaVariable.h"

CreditoCuotaVariable::CreditoCuotaVariable(int deudaCuotaFija):Credito(deudaCuotaFija)
{
}

CreditoCuotaVariable::~CreditoCuotaVariable()
{
}

string CreditoCuotaVariable::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"CreditoCuotaVariable\",\"deuda cuota variable\":"<<deudaCuotaFija<<"}";
	return ss.str();
}

