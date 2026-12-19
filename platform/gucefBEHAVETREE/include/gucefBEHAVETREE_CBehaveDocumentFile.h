/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H
#define GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The files of the behaviour documents. A document file is named "<name>.<kind>.<codec>", for example "wolf.gupbt.json".
 *  The kind is the first extension and names the format, the last extension names the data store codec of the
 *  CORE codec registry that reads and writes the file: "json" for the text form, "dnc" for the binary data node form,
 *  "xml" and so on. A document is never read as json by assumption.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveDocumentFile
{
    public:

    /** The codec that the last extension of the file name selects from the codec registry */
    static bool GetCodecForFileName( const CString& path, CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec );

    /** The file name of a document: "<name>.<kind>.<codec>", the kind is given with its leading dot */
    static CString MakeFileName( const CString& name, const CString& kindExtension, const CString& codecName );

    /** Reads the file with the codec of its last extension */
    static bool LoadTree( const CString& path, CORE::CDataNode& tree );

    /** Writes the tree to the file with the codec of its last extension */
    static bool StoreTree( const CString& path, const CORE::CDataNode& tree );

    /** The node that holds the members of the document: the tree itself, or its only child when the tree is a wrapper of the codec */
    static const CORE::CDataNode& FindDocument( const CORE::CDataNode& tree );

    private:

    CBehaveDocumentFile( void );    /**< not implemented, only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H ? */
