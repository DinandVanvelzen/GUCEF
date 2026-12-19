/*
 *  assetpluginMAYA: CMayaCommandExecutor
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#include "assetpluginMAYA_CMayaScene.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#include "assetpluginMAYA_CMayaStatement.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASTATEMENT_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Executes the commands that a Maya scene file consists of (createNode, setAttr, connectAttr, select, rename, parent,
 *  currentUnit, fileInfo, requires and file) into a CMayaScene. The reader of the ASCII encoding gives it the commands as
 *  the file has them, the reader of the binary encoding gives it the commands that its chunks stand for. Commands of
 *  another kind are counted and reported, not executed.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaCommandExecutor
{
    public:

    CMayaCommandExecutor( CMayaScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath );

    ~CMayaCommandExecutor();

    void Execute( const CMayaStatement& statement );

    /**
     *  Stores the value of an attribute: 'plugText' is the attribute with or without its node ("pCube1.t", ".t"), 'type' the
     *  data type ("double3"), 'size' the number of elements that the command declared, -1 for none. 'numbers' are the values
     *  without the count that the array types start with, 'tokens' the text of a type that is not decoded ("polyFaces").
     */
    void SetAttribute( const CORE::CString& plugText, const CORE::CString& type, Int32 size, const GUCEF::vector< Float64 >& numbers, const CORE::CString::StringVector& strings, const CORE::CString::StringVector& tokens );

    /** The number of commands that did something to the scene */
    UInt32 GetExecutedCount( void ) const;

    /** Reports what the commands left out: unknown commands, nodes that were not created, plug-ins the file requires */
    void Finish( void );

    private:

    CMayaCommandExecutor( const CMayaCommandExecutor& src );
    CMayaCommandExecutor& operator=( const CMayaCommandExecutor& src );

    void ExecuteCreateNode( const CMayaStatement& statement );

    void ExecuteSetAttr( const CMayaStatement& statement );

    void ExecuteConnectAttr( const CMayaStatement& statement );

    void ExecuteSelect( const CMayaStatement& statement );

    void ExecuteRename( const CMayaStatement& statement );

    void ExecuteParent( const CMayaStatement& statement );

    void ExecuteCurrentUnit( const CMayaStatement& statement );

    void ExecuteRequires( const CMayaStatement& statement );

    void ExecuteFile( const CMayaStatement& statement );

    CMayaScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourcePath;
    Int32 m_current;
    UInt32 m_executed;
    UInt32 m_unknownTargets;
    UInt32 m_nameCounter;
    GUCEF::map< CORE::CString, UInt32 > m_nextAvailable;
    GUCEF::map< CORE::CString, UInt32 > m_unknownCommands;
    CORE::CString::StringVector m_plugins;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H ? */
