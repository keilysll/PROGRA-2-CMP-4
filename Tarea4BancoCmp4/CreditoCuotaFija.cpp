#include "CreditoCuotaFija.h"

CreditoCuotaFija::CreditoCuotaFija(int deudaCuotaFija):Credito(deudaCuotaFija)
{
}

CreditoCuotaFija::~CreditoCuotaFija()
{
}

string CreditoCuotaFija::toJson()
{
	stringstream ss;
	ss << "{\"tipo\":\"CreditoCuotaFija\",\"deuda cuota fija\":"<<deudaCuotaFija<<"}";
	return ss.str();
}
