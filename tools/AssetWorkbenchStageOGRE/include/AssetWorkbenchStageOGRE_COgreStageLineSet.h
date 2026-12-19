/*
 *  AssetWorkbenchStageOGRE: a set of line segments on an Ogre manual object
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGELINESET_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGELINESET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreManualObject.h>

#ifndef ASSETWORKBENCHLIB_CISTAGELINESET_H
#include "AssetWorkbenchLib_CIStageLineSet.h"
#define ASSETWORKBENCHLIB_CISTAGELINESET_H
#endif /* ASSETWORKBENCHLIB_CISTAGELINESET_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The line set of the Ogre 1.x stage: the segments are drawn by a dynamic manual object of the scene of the stage with the lines
 *  material (COgreWorkbenchStage::FillLineObject()). The stage makes the sets, owns them and tells them when the manual object is gone
 *  (Detach()); a set without a manual object ignores every call.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageLineSet : public ASSETWORKBENCH::CIStageLineSet
{
    public:

    /** 'stage' is told that its picture changed after every call that changes what the set draws */
    COgreStageLineSet( ASSETWORKBENCH::CIWorkbenchStage& stage, Ogre::ManualObject* object );

    virtual ~COgreStageLineSet() GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetLines( const ASSETWORKBENCH::TStageLineVertexVector& lines ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Clear( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The visibility flags of the manual object are the bits of the kind */
    virtual void SetVisibilityKind( ASSETWORKBENCH::EStageVisibilityKind kind ) GUCEF_VIRTUAL_OVERRIDE;

    /** The camera of the stage tells before every picture whether the letters can be read; the listener is taken off the camera by a height of zero or the end of the set */
    virtual void SetLetterFade( Float32 letterHeight ) GUCEF_VIRTUAL_OVERRIDE;

    /** Draws with another manual object of the same stage, NULL with none */
    void Attach( Ogre::ManualObject* object );

    void Detach( void );

    Ogre::ManualObject* GetManualObject( void ) const;

    private:

    class CLetterFader;

    COgreStageLineSet( const COgreStageLineSet& src );
    COgreStageLineSet& operator=( const COgreStageLineSet& src );

    private:

    ASSETWORKBENCH::CIWorkbenchStage& m_stage;
    void RemoveFader( void );

    private:

    Ogre::ManualObject* m_object;
    CLetterFader* m_fader;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGELINESET_H ? */
