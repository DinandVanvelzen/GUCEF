/*
 *  AssetWorkbenchStageOGRENEXT: a set of line segments of the stage of the cook target ogrenext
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGELINESET_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGELINESET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGELINESET_H
#include "AssetWorkbenchLib_CIStageLineSet.h"
#define ASSETWORKBENCHLIB_CISTAGELINESET_H
#endif /* ASSETWORKBENCHLIB_CISTAGELINESET_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A named set of line segments of a stage: a dynamic v2 manual object in a node of its own, drawn with an HLMS Unlit datablock
 *  that takes the colour of the vertices. The visibility flags of the object are the bits of the visibility kind, so that a view
 *  can leave the kind out.
 *
 *  SetLines() with the number of vertices of the lines it replaces writes into the buffers there are, as long as the buffers are
 *  not written twice in one frame; other numbers make the buffers again.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageLineSet : public ASSETWORKBENCH::CIStageLineSet
{
    public:

    /**
     *  Makes the manual object below 'parentNode' (the root node for NULL) of 'sceneManager'. 'datablockName' is a datablock of
     *  HlmsUnlit; 'stage' is told that its picture changed after every call that changes what the set draws
     */
    COgreNextStageLineSet( ASSETWORKBENCH::CIWorkbenchStage& stage, Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode,
                           const CORE::CString& name, const CORE::CString& datablockName, ASSETWORKBENCH::EStageVisibilityKind kind );

    virtual ~COgreNextStageLineSet() GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetLines( const ASSETWORKBENCH::TStageLineVertexVector& lines ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Clear( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The visibility flags of the manual object are the bits of the kind */
    virtual void SetVisibilityKind( ASSETWORKBENCH::EStageVisibilityKind kind ) GUCEF_VIRTUAL_OVERRIDE;

    /** Kept for ApplyLetterFade(); a height of zero or less takes the fading away and shows the set again */
    virtual void SetLetterFade( Float32 letterHeight ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Shows or hides the set by whether letters of the height of SetLetterFade() can be read from the camera. Called by the stage
     *  before every picture; without a letter height nothing changes
     */
    void ApplyLetterFade( const Float32 cameraPosition[ 3 ], bool orthographic, Float32 fieldOfViewDegrees, Float32 orthoHeight, UInt32 viewHeightInPixels );

    /** True when the set was made: the manual object is there */
    bool IsValid( void ) const;

    const CORE::CString& GetName( void ) const;

    /** What SetVisible() was last given; a set that is faded out by the letter fade still answers true */
    bool GetVisible( void ) const;

    /** Whether the manual object is drawn now: visible, with lines and not faded out */
    bool IsDrawn( void ) const;

    ASSETWORKBENCH::EStageVisibilityKind GetVisibilityKind( void ) const;

    /** The number of vertices that the set draws */
    UInt32 GetVertexCount( void ) const;

    /** How many times the vertex and index buffers were made since the set was made: stays the same while SetLines() is given the same number of vertices */
    UInt32 GetBufferCreationCount( void ) const;

    /** The object of the set, NULL when it is not made */
    Ogre::ManualObject* GetManualObject( void ) const;

    /** Takes the object and its node out of the scene; the set draws nothing after it */
    void Shutdown( void );

    private:

    COgreNextStageLineSet( const COgreNextStageLineSet& src );
    COgreNextStageLineSet& operator=( const COgreNextStageLineSet& src );

    UInt32 GetFrameCount( void ) const;
    void ApplyVisibility( void );

    private:

    ASSETWORKBENCH::CIWorkbenchStage& m_stage;
    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_node;
    Ogre::ManualObject* m_object;
    CORE::CString m_name;
    CORE::CString m_datablockName;
    ASSETWORKBENCH::EStageVisibilityKind m_kind;
    UInt32 m_vertexCount;
    UInt32 m_writtenFrame;
    UInt32 m_bufferCreations;
    Float32 m_letterHeight;
    Float32 m_center[ 3 ];          /**< the middle of the box around the vertices, in the space of the node */
    bool m_hasSection;              /**< the object holds a section that was written */
    bool m_visible;
    bool m_readable;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGELINESET_H ? */
