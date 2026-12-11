#pragma once

#define min(a,b)		((a)>(b)?(b):(a))
#define max(a,b)		((a)>(b)?(a):(b))
#define clamp(x,lower,upper)	(max(min(x,upper),lower))
