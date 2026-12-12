/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTCONANRECIPE_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTCONANRECIPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the Conan recipes of CConanRecipeGenerator: the package names, the package type and options of a shared
 *  library, a static library and a header location, the requires (also those of one platform only) and that
 *  executables get no recipe
 */
void
PerformConanRecipeTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTCONANRECIPE_H ? */
