/*
 *  assetpluginUNITY: finds the behavior trees in the files of a Unity project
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H
#include "gucefBEHAVETREE_CBehaveSourceConverter.h"
#define GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H
#endif /* GUCEF_BEHAVETREE_CBEHAVESOURCECONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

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

class CUnityProject;

/**
 *  What the readers of the behavior tree packages for Unity share: the types of C# as key types, the values of a serialised
 *  object, the names of referenced assets, the descriptions of the script classes, and the data objects of a finished tree.
 *  A reader makes CBehaveSourceNode objects from the file and hands their root to ConvertToScene().
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityBehaviorReader : public BEHAVETREE::CBehaveSourceConverter
{
    public:

    CUnityBehaviorReader( CUnityProject& project, BEHAVETREE::CBehaveTreeImport& result );

    virtual ~CUnityBehaviorReader();

    /** "GameObject" for "UnityEngine.GameObject, UnityEngine.CoreModule", "List<GameObject>" for the reflection form of a generic list */
    static CORE::CString GetShortTypeName( const CORE::CString& typeName );

    /** The part of the reflection form of a generic type between its brackets, the type itself for another type */
    static CORE::CString GetTypeArgument( const CORE::CString& typeName );

    /** A blackboard key for a variable of the C# type; types that no key type holds become objects with the type as their class */
    static BEHAVETREE::CBlackboardKeyDefinition MakeKey( const CORE::CString& name, const CORE::CString& typeName, const CORE::CVariant& initialValue );

    /** The text of a value as the type wants it */
    static CORE::CVariant MakeValue( const CORE::CString& typeName, const CORE::CString& text );

    /**
     *  The comparison that a value of an enumeration names: "GreaterOrEqual", "LessThanOrEqualTo", "EqualTo".
     *  @param names the names of the values by their number, for a file that holds the number
     */
    static bool GetComparison( const CORE::CString& value, const char* const* names, const UInt32 nameCount, BEHAVETREE::TBlackboardOperation& operation );

    /** Whether the full class name of the node starts with the namespace */
    static bool IsClassInNamespace( const BEHAVETREE::CBehaveSourceNode& source, const CORE::CString& prefix );

    protected:

    typedef BEHAVETREE::CBehaveSourceNode::TNodeVector  TNodeVector;

    CUnityProject& GetProject( void );

    /** The path in the pack of the asset that a reference names, and its relation; the reference itself when the pack does not have it, empty for none */
    CORE::CString DescribeObject( const CUnityReference& reference );

    /** The name of the tree in a referenced asset, empty when the reference names none */
    CORE::CString GetTreeName( const CUnityReference& reference );

    /** The member of a mapping of a Unity file as a property: a value, a vector, a reference to an asset or composed data */
    BEHAVETREE::CBehaveSourceField MakeField( const CORE::CString& name, const CORE::CString& typeName, const CORE::CDataNode& mapping, const CORE::CString& member );

    /** "x,y,z" for a mapping of numbers, empty for another node */
    static CORE::CString GetVectorText( const CORE::CDataNode& mapping );

    /** The description of a class from its script in the pack; false when there is none. The base class is empty for a class without one */
    bool FindScriptType( const CORE::CString& className, BEHAVETREE::CBehaveTypeDescriptor& type, CORE::CString& baseClass );

    /** A description from the file of the tree, for a class without a script or a member that its script does not describe */
    void AddTypeHint( const BEHAVETREE::CBehaveTypeDescriptor& type );

    /**
     *  Converts the tree, completes the documents and adds them to the scene of the project: the tree, its blackboard, its view
     *  data and the descriptions of its external classes. What stays external and the notes go to the report.
     *  @param className the class of the source object
     */
    bool ConvertToScene( const BEHAVETREE::CBehaveSourceNode& root, const TNodeVector& parkedNodes, const CORE::CString& className );

    private:

    class CScriptType
    {
        public:

        bool isFound;
        BEHAVETREE::CBehaveTypeDescriptor type;
        CORE::CString baseClass;

        CScriptType( void );
    };
    typedef GUCEF::map< CORE::CString, CScriptType >                            TScriptTypeMap;
    typedef GUCEF::map< CORE::CString, BEHAVETREE::CBehaveTypeDescriptor >      TTypeMap;

    void AddTypes( void );

    CUnityProject& m_project;
    ASSETCONVERTER::CAssetReference::TReferenceVector m_references;
    TScriptTypeMap m_scriptTypes;
    TTypeMap m_typeHints;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYBEHAVIORREADER_H ? */
