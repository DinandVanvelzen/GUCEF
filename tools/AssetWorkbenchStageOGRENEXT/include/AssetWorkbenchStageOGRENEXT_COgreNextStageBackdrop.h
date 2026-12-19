/*
 *  AssetWorkbenchStageOGRENEXT: the backdrop of the stage of the cook target ogrenext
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKDROP_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKDROP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class Rectangle2D;
    class SceneManager;
    class SceneNode;
    class TextureGpu;
}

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
 *  What a stage draws behind its content: a picture, fitted to the size of the photo that the preview stands for, and squares of two
 *  greys where the preview is transparent (a background colour with alpha below 1, or a picture with alpha). Both are rectangles
 *  of the 2D kind of OgreNext in render queues before the content, drawn without depth, in the visibility kind
 *  STAGEVISIBILITY_BACKGROUNDIMAGE so that a view or a photo can leave them out. The rectangles are in the coordinates of the view
 *  that draws them: (-1, -1) is its lower left and (1, 1) its upper right.
 *
 *  The squares are a texture of the size of the part of the view they cover, written for that size, so that a square is
 *  CheckerSquarePixels pixels wide from the upper left corner of the view.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageBackdrop
{
    public:

    /** The width of a square of the transparency pattern, in pixels */
    static const UInt32 CheckerSquarePixels = 12;

    /** The longest side of the texture of a picture; a larger picture is made smaller to it */
    static const UInt32 MaxPictureSide = 4096;

    /**
     *  The visibility flag of the rectangle that fills a view with the background colour. It is no kind of EStageVisibilityKind: a
     *  view that is one of several or one that a photo frame narrows has it, a photo does not draw it
     */
    static const UInt32 ViewFillVisibilityFlag = 0x2000;

    COgreNextStageBackdrop( void );

    ~COgreNextStageBackdrop();

    /** Makes the node of the rectangles in the scene manager; 'name' tells the datablocks and textures of the stage from those of another */
    bool Initialize( Ogre::SceneManager& sceneManager, const CORE::CString& name );

    /** Takes the rectangles, their textures and datablocks out of the scene manager, which has to be there still */
    void Release( void );

    /**
     *  Shows the picture (nothing for a picture without a pointer: the picture is taken away). False with the reason in the log when
     *  the picture cannot be shown; the stage shows none then
     */
    bool SetImage( const IMAGE::TPixelMapPtr& image, ASSETWORKBENCH::CPhotoBackgroundCompositor::EImageFit fit );

    bool HasImage( void ) const;

    /**
     *  Shows or hides the rectangle that fills every view with the colour. The render target is cleared in one colour for all of it:
     *  where the views do not take all of the target (several views, the frame of a photo) the target keeps its clear colour
     *  between them and the views are filled with this one
     */
    void SetViewFill( bool shown, Float32 red, Float32 green, Float32 blue );

    /** The size of the photo the picture is fitted to; 0 by 0 for the size of the view */
    void SetOutputSize( UInt32 width, UInt32 height );

    /**
     *  Places the picture and the squares for a view of the size and the alpha of the background colour; hides what has no
     *  reason to show. Call it whenever the picture, the output size, the size of the view or the alpha changes
     */
    void Update( UInt32 viewWidth, UInt32 viewHeight, Float32 backgroundAlpha );

    /** The corners (left, top, right, bottom) of the picture in the coordinates of the view; false without a picture */
    bool GetImageCorners( Float32& left, Float32& top, Float32& right, Float32& bottom ) const;

    /** Whether the squares are shown */
    bool IsCheckerVisible( void ) const;

    /** The datablock of the picture, a name that is empty without one */
    const CORE::CString& GetImageDatablockName( void ) const;

    private:

    COgreNextStageBackdrop( const COgreNextStageBackdrop& src );
    COgreNextStageBackdrop& operator=( const COgreNextStageBackdrop& src );

    /** Makes a rectangle of the 2D kind in the node, in the render queue, with the visibility flags; NULL with the reason in the log */
    Ogre::Rectangle2D* MakeRectangle( UInt8 renderQueue, UInt32 visibilityFlags );

    /** Writes the squares for a region of the view of this size and position into the texture of the squares, made again when its size changed */
    bool WriteChecker( UInt32 regionLeft, UInt32 regionTop, UInt32 regionWidth, UInt32 regionHeight );

    void ReleaseImage( void );

    void ReleaseChecker( void );

    void ReleaseFill( void );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::SceneNode* m_node;
    CORE::CString m_name;
    UInt32 m_counter;

    Ogre::Rectangle2D* m_imageRectangle;
    Ogre::TextureGpu* m_imageTexture;
    CORE::CString m_imageDatablockName;
    UInt32 m_imageWidth;
    UInt32 m_imageHeight;
    bool m_imageHasAlpha;
    ASSETWORKBENCH::CPhotoBackgroundCompositor::EImageFit m_fit;
    UInt32 m_outputWidth;
    UInt32 m_outputHeight;
    Float32 m_corners[ 4 ];

    Ogre::Rectangle2D* m_fillRectangle;
    CORE::CString m_fillDatablockName;
    bool m_fillShown;

    Ogre::Rectangle2D* m_checkerRectangle;
    Ogre::TextureGpu* m_checkerTexture;
    CORE::CString m_checkerDatablockName;
    UInt32 m_checkerWidth;
    UInt32 m_checkerHeight;
    UInt32 m_checkerLeft;
    UInt32 m_checkerTop;
    bool m_checkerVisible;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKDROP_H ? */
