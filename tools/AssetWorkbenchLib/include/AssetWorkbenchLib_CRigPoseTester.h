/*
 *  AssetWorkbenchLib: the test strip of the rig: bend, twist and stretch of a joint or a chain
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

#ifndef ASSETWORKBENCHLIB_CRIGPOSETESTER_H
#define ASSETWORKBENCHLIB_CRIGPOSETESTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The live deformation test of a skinned model: a bend about the side axis of the bones, a
 *  twist about their own axis and a stretch along it, on one joint or on the chain below it (the child with the longest chain is
 *  followed; the bend and the twist are spread over the joints of the chain, which curls it). A positive bend lifts. The bones are
 *  controlled by hand while posed; Reset() puts them back in their rest pose. Nothing of this is saved. Use it on the thread of
 *  the renderer.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigPoseTester
{
    public:

    class ASSETWORKBENCHLIB_PUBLIC_CPP SSettings
    {
        public:

        bool wholeChain;
        Float32 bendDegrees;        /**< -90 .. 90 */
        Float32 twistDegrees;       /**< -90 .. 90 */
        Float32 stretch;            /**< 0.5 .. 2, 1 for none */

        SSettings( void );
        void Clamp( void );
        /** Nothing is bent, twisted or stretched */
        bool IsRest( void ) const;
    };

    CRigPoseTester( void );

    /** Puts back what was posed before and poses the joint (or its chain) of the skeleton of the model; false with the reason */
    bool Apply( CIStageModel& model, const CORE::CString& joint, const SSettings& settings, CORE::CString& problem );

    /** The bones this posed are back in their rest pose; 'model' may be NULL (the model is gone: they are forgotten) */
    void Reset( CIStageModel* model );

    bool IsPosed( void ) const;

    /** The bones that were posed, the joint first */
    const CORE::CString::StringVector& GetBones( void ) const;
    const CORE::CString& GetJoint( void ) const;
    const SSettings& GetSettings( void ) const;

    private:

    SSettings m_settings;
    CORE::CString m_joint;
    CORE::CString::StringVector m_bones;
    CORE::CString::StringVector m_moved;        /**< the bones that were moved or turned */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGPOSETESTER_H ? */
