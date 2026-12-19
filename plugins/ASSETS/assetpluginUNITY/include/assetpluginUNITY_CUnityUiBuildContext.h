/*
 *  assetpluginUNITY: what the conversion of the UI of one asset shares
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_GUI_EWIDGETPROPERTY_H
#include "gucefGUI_EWidgetProperty.h"
#define GUCEF_GUI_EWIDGETPROPERTY_H
#endif /* GUCEF_GUI_EWIDGETPROPERTY_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H
#include "assetpluginUNITY_CUnityUiTree.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUITREE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIRESOURCES_H
#include "assetpluginUNITY_CUnityUiResources.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIRESOURCES_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIRESOURCES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the conversion of the UI of one asset shares: the project it reads from and reports to, the nodes with their components, the
 *  images and fonts of the layout, which nodes a widget of the layout already stands for (the parts of a slider, the text of a button),
 *  and the writing of widget properties, facts and report items.
 *
 *  A fact is something of the source that the layout has no property for: it is kept as an attribute of the node "UnityFacts" of the
 *  widget (layouts keep nodes they do not know), so the layout loses nothing, and the report says so.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiBuildContext
{
    public:

    CUnityUiBuildContext( CUnityProject& project, const CUnityUiTree& tree );

    CUnityProject& GetProject( void );
    const CUnityUiTree& GetTree( void ) const;
    CUnityUiResources& GetResources( void );

    /** Whether a widget of the layout stands for the node already (a part of a slider, the text of a button) */
    bool IsConsumed( UInt32 node ) const;
    void Consume( UInt32 node );
    void ConsumeSubtree( UInt32 node );

    /** Sets a property of a widget node; an empty value leaves it out */
    void SetProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, const CORE::CString& value ) const;
    void SetBoolProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, bool value ) const;
    void SetIntProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, Int32 value ) const;
    void SetFloatProperty( CORE::CDataNode& widget, GUI::EWidgetProperty property, Float32 value ) const;

    /** Sets the list property Bindings: one entry per line */
    void SetBindings( CORE::CDataNode& widget, const CORE::CString::StringVector& bindings ) const;

    /** Keeps a fact of the source with the widget, in the node "UnityFacts" */
    void AddFact( CORE::CDataNode& widget, const CORE::CString& name, const CORE::CString& value ) const;

    /** Report items of the node; the same node and message are reported once */
    void Info( UInt32 node, const CORE::CString& message );
    void Approximate( UInt32 node, const CORE::CString& message );
    void Skip( UInt32 node, const CORE::CString& message );
    void Warn( UInt32 node, const CORE::CString& message );

    /** A report item about the layout as a whole (a limit of the layout format) rather than about a node */
    void ApproximateLayout( const CORE::CString& message );

    /** The path in the pack of the asset a GUID leads to, empty when the pack has none; the VFS path and the GUID are given back */
    CORE::CString ResolvePackPath( const CORE::CString& guid, CORE::CString& vfsPath );

    /** Notes that a pixel value of the layout was rounded to whole pixels (the layout format holds whole pixels) */
    void NoteRounded( void );
    bool HasRounded( void ) const;

    private:

    CUnityUiBuildContext( const CUnityUiBuildContext& src );            /**< not implemented */
    CUnityUiBuildContext& operator=( const CUnityUiBuildContext& src ); /**< not implemented */

    CUnityProject& m_project;
    const CUnityUiTree& m_tree;
    CUnityUiResources m_resources;
    GUCEF::vector< bool > m_consumed;
    bool m_rounded;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIBUILDCONTEXT_H ? */
