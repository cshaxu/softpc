#include "lib/types/scalar_interface.h"
#include "insignia.h"
#include "cfpu_def.h"

#include <assert.h>

int main(void)
{
    fenv_t saved;
    assert(fegetenv(&saved) == 0);
    HostSetRoundToNearest();
    assert(fegetround() == FE_TONEAREST);
    HostSetRoundDown();
    assert(fegetround() == FE_DOWNWARD);
    HostSetRoundUp();
    assert(fegetround() == FE_UPWARD);
    HostSetRoundToZero();
    assert(fegetround() == FE_TOWARDZERO);

    HostClearExceptions();
    assert(!HostGetOverflowException());
    assert(!HostGetUnderflowException());
    assert(!HostGetPrecisionException());
    assert(feraiseexcept(FE_OVERFLOW) == 0);
    assert(HostGetOverflowException());
    assert(!HostGetUnderflowException());
    HostClearExceptions();
    assert(feraiseexcept(FE_UNDERFLOW) == 0);
    assert(HostGetUnderflowException());
    assert(!HostGetOverflowException());
    HostClearExceptions();
    assert(feraiseexcept(FE_INEXACT) == 0);
    assert(HostGetPrecisionException());
    assert(!HostGetOverflowException());
    assert(!HostGetUnderflowException());
    HostClearExceptions();
    assert(fetestexcept(FE_ALL_EXCEPT) == 0);
    assert(feraiseexcept(FE_OVERFLOW | FE_INEXACT) == 0);
    assert((fpgetsticky() & (FP_X_OFL | FP_X_UFL | FP_X_IMP)) == (FP_X_OFL | FP_X_IMP));
    assert(HostGetOverflowException() && HostGetPrecisionException());
    assert(!HostGetUnderflowException());
    assert(fegetround() == FE_TOWARDZERO);
    assert(fesetenv(&saved) == 0);
    return 0;
}

