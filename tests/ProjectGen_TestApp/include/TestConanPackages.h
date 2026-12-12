#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTCONANPACKAGES_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTCONANPACKAGES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the Conan package provider: reading a package set manifest with Conan references (recipe revision, package id,
 *  package revision), the "conan-prev:" checksum check, the layout Describe reports for an unpacked prefix, and, on
 *  Linux, fetching, verifying and unpacking with a stand-in for the conan program that works offline
 */
void
PerformConanPackagesTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTCONANPACKAGES_H ? */
