/*
 *  AssetWorkbenchLib: the engine half of a material shown in a stage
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

#ifndef ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H
#define ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#include "AssetWorkbenchLib_CIStageObject.h"
#define ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#endif /* ASSETWORKBENCHLIB_CISTAGEOBJECT_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEPRIMITIVE_H
#include "AssetWorkbenchLib_EStagePrimitive.h"
#define ASSETWORKBENCHLIB_ESTAGEPRIMITIVE_H
#endif /* ASSETWORKBENCHLIB_ESTAGEPRIMITIVE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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

class CModelView;

/** The engine half of a material preview in a stage (the engine half of CMaterialView) */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageMaterialPreview : public CIStageObject
{
    public:

    virtual ~CIStageMaterialPreview();

    /** Shows a material the engine knows, on a shape */
    virtual bool Show( const CORE::CString& group, const CORE::CString& materialName, EStagePrimitive primitive ) = 0;

    /** Reads a material file of the VFS and shows its first material */
    virtual bool ShowFile( const CORE::CString& vfsPath, EStagePrimitive primitive ) = 0;

    /**
     *  Reads the material script of a resource group (a Wavefront material library as well, when the line has a translation for it),
     *  makes its materials known to the engine and shows the first one on a shape. 'materialNames' receives the names of the
     *  materials the script defines. False with the reason in the log when the script cannot be read or defines no material
     */
    virtual bool ShowScript( const CORE::CString& group, const CORE::CString& scriptName, EStagePrimitive primitive, CORE::CString::StringVector& materialNames ) = 0;

    virtual void Clear( void ) = 0;

    /** The preview shape as a model of the stage: the shell frames it and updates it like a model */
    virtual CModelView& GetModelView( void ) = 0;

    virtual void WriteInspectorData( CORE::CDataNode& root ) const = 0;

    virtual void GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const = 0;

    virtual bool ApplyProperty( const CORE::CString& path, const CORE::CString& value ) = 0;

    /** The kind of adjustment a material edit writes for this line: "ogre-material" or "ogrenext-hlms" */
    virtual CORE::CString GetAdjustmentKind( void ) const = 0;

    protected:

    CIStageMaterialPreview( void );

    private:

    CIStageMaterialPreview( const CIStageMaterialPreview& src );
    CIStageMaterialPreview& operator=( const CIStageMaterialPreview& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEMATERIALPREVIEW_H ? */
