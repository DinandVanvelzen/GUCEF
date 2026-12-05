/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_ANIMATION_CRIGBUILTINDATA_H
#define GUCEF_ANIMATION_CRIGBUILTINDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGALIASTABLE_H
#include "gucefANIMATION_CRigAliasTable.h"
#define GUCEF_ANIMATION_CRIGALIASTABLE_H
#endif /* GUCEF_ANIMATION_CRIGALIASTABLE_H ? */

#ifndef GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#include "gucefANIMATION_CRigSynonymTable.h"
#define GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#endif /* GUCEF_ANIMATION_CRIGSYNONYMTABLE_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The delivered rig definitions, compiled in so the module works without a data mount: the profiles "humanoid",
 *  "quadruped", "bird", "serpent" and the empty template "custom", the alias tables of the humanoid naming families
 *  and generic ones of the other profiles, and the synonym table "generic". The files in the data folder of the module
 *  (rigprofiles) hold the same definitions.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigBuiltInData
{
    public:

    typedef GUCEF::vector< TRigProfilePtr > TProfileVector;
    typedef GUCEF::vector< TRigAliasTablePtr > TAliasTableVector;

    /** Appends new instances of the profiles */
    static void CreateProfiles( TProfileVector& profiles );

    static void CreateAliasTables( TAliasTableVector& tables );

    static TRigSynonymTablePtr CreateSynonymTable( void );

    private:

    CRigBuiltInData( void );    /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGBUILTINDATA_H ? */
