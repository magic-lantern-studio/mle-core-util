/**
 * @file logExample.c
 *
 * An example of the Magic Lantern logging API (mle/mlLog.h). Run it with
 * MLE_DEBUG="title.*" to see the informative and debug messages too.
 */

#include "mle/mlLog.h"

int main(void)
{
    const char *scene = "intro";
    int actors = 3;

    /* Messages go to stderr; append them to a file as well. */
    if (! mlLogSetFile("logExample.log"))
        MLE_LOG_WARN("title", "cannot write logExample.log");

    /* Always written. */
    MLE_LOG_ERROR("title", "cannot open scene '%s'", scene);
    MLE_LOG_WARN("title", "using the default stage");

    /* Written when the filter enables title.info or title.debug. */
    MLE_LOG_INFO("title", "loaded %d actors", actors);
    MLE_LOG_DEBUG("title", "scene name is %d bytes long", 5);

    mlLogSetFile(NULL);
    return 0;
}
