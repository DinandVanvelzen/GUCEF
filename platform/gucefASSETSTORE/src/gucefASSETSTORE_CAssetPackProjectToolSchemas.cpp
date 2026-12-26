/*
 *  gucefASSETSTORE: the JSON schemas of the operations on pack projects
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#include "gucefASSETSTORE_CAssetPackProjectToolSchemas.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const PackProjectListInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"cursor\":{\"type\":\"string\",\"description\":",
    "\"the cursor of the page before\"},\"limit\":{\"type\":\"integer\",\"description\":",
    "\"the most entries of a page\",\"minimum\":1,\"maximum\":500,\"default\":100}},\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectListOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"projects\":{\"type\":\"array\",\"items\":{\"type\":\"object\",",
    "\"properties\":{\"project\":{\"type\":\"string\",\"minLength\":1},\"name\":{\"type\":\"string\"},\"items\":{",
    "\"type\":\"integer\",\"minimum\":0},\"open\":{\"type\":\"integer\",\"minimum\":0}},\"required\":[\"project\",",
    "\"name\"]}},\"nextCursor\":{\"type\":\"string\"}},\"required\":[\"projects\"]}",
    GUCEF_NULL
};

const char* const PackProjectGetInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1}},\"required\":[",
    "\"project\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectGetOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"minLength\":1},\"name\":{\"type\":\"string\"},\"targets\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"object\"}},\"packs\":{\"type\":\"array\",\"items\":{\"type\":\"object\"},\"description\":",
    "\"with the settings of each output after presets, profile and overrides in \\\"effective\\\"\"},\"mounts\":{",
    "\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"indexes\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"object\"}},\"itemCount\":{\"type\":\"integer\",\"minimum\":0},\"statusCounts\":{\"type\":\"object\",",
    "\"description\":\"the number of items per status, open and linked without looking at the sources\"},\"problems\"",
    ":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[",
    "\"note\",\"warning\",\"error\"]},\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},",
    "\"itemId\":{\"type\":\"string\"},\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{",
    "\"type\":\"string\"}},\"required\":[\"severity\",\"code\",\"text\"]}},\"titleId\":{\"type\":\"string\"},",
    "\"view\":{\"type\":\"object\"},\"licence\":{\"type\":\"object\"},",
    "\"cacheLimitInBytes\":{\"type\":\"integer\",\"minimum\":0},\"savedCount\":{\"type\":\"integer\",\"minimum\":0}},",
    "\"required\":[\"project\",\"revision\",\"name\"]}",
    GUCEF_NULL
};

const char* const PackProjectCreateInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"name\":{\"type\":",
    "\"string\",\"minLength\":1},\"apply\":{\"type\":\"boolean\",\"description\":",
    "\"true changes the project, false gives a preview\",\"default\":false}},\"required\":[\"project\",\"name\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectCreateOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"applied\":{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},",
    "\"changes\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"problems\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]}",
    ",\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"applied\",\"revision\",\"problems\"]}",
    GUCEF_NULL
};

const char* const PackProjectEditInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"description\":",
    "\"the revision the change is based on; it is refused when the project has another one\"},\"apply\":{\"type\":",
    "\"boolean\",\"description\":\"true changes the project, false gives a preview\",\"default\":false},",
    "\"operations\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"set\":{\"type\":\"string\",",
    "\"enum\":[\"settings\",\"mount\",\"target\",\"variant\",\"pack\",\"index\",\"diagram\"]},\"remove\":{\"type\":",
    "\"string\",\"enum\":[\"mount\",\"target\",\"variant\",\"pack\",\"index\",\"diagram\"]},\"id\":{\"type\":",
    "\"string\",\"description\":\"the id or name of the entry; of a diagram the id of its item\"},\"parent\":{",
    "\"type\":\"string\",\"description\":\"the target of a variant\"},\"value\":{\"type\":\"object\",\"description\":",
    "\"the members to set; the others stay, and a member with null goes. settings: name, titleId, ",
    "cacheLimitInBytes, view (pixelSizeAtNearest in metres, gives the textures of models their size), licence (name, restrictions) of the files of the folder mounts. mount: kind (assetStore or folder), storeId, path, licence. variant: profile, overrides. ",
    "pack: variants, outputName, configuration. index: item, codec, references, roots, ignoreRoots, onMissing\"}},\"additionalProperties\":false},",
    "\"minItems\":1}},\"required\":[\"project\",\"operations\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectEditOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"applied\":{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},",
    "\"changes\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"problems\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]}",
    ",\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"applied\",\"revision\",\"problems\"]}",
    GUCEF_NULL
};

const char* const PackProjectItemsInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"items\":{\"type\":",
    "\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},\"status\":{\"type\":\"string\",\"enum\":[\"open\",",
    "\"linked\",\"ready\",\"changed\",\"unavailable\",\"blocked\"]},\"type\":{\"type\":\"string\"},\"pack\":{\"type\"",
    ":\"string\"},\"variant\":{\"type\":\"string\"},\"text\":{\"type\":\"string\",\"description\":",
    "\"words of the id, path or note\"},\"cursor\":{\"type\":\"string\",\"description\":",
    "\"the cursor of the page before\"},\"limit\":{\"type\":\"integer\",\"description\":",
    "\"the most entries of a page\",\"minimum\":1,\"maximum\":500,\"default\":100},\"planned\":{\"type\":\"boolean\",",
    "\"description\":\"false reads the project alone, without the status and the sizes that a plan finds\",",
    "\"default\":true}},\"required\":[\"project\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectItemsOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"items\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},",
    "\"nextCursor\":{\"type\":\"string\"},\"revision\":{\"type\":\"string\"},\"total\":{\"type\":\"integer\",",
    "\"minimum\":0}},\"required\":[\"items\"]}",
    GUCEF_NULL
};

const char* const PackProjectItemsEditInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"description\":",
    "\"the revision the change is based on; it is refused when the project has another one\"},\"apply\":{\"type\":",
    "\"boolean\",\"description\":\"true changes the project, false gives a preview\",\"default\":false},",
    "\"operations\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"action\":{\"type\":",
    "\"string\",\"enum\":[\"add\",\"change\",\"remove\",\"link\",\"unlink\",\"accept\",\"pin\",\"unpin\"]},\"id\":{",
    "\"type\":\"string\"},\"item\":{\"type\":\"object\"},\"mount\":{\"type\":\"string\"},\"path\":{\"type\":",
    "\"string\"},\"exactFile\":{\"type\":\"boolean\"},\"without\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1},\"description\":",
    "\"for a link to a folder: the files that are left out, names or paths below it with * and ?\"},\"originalMount\":{\"type\":\"string\"},",
    "\"originalPath\":{\"type\":\"string\",\"description\":",
    "\"the original of a file or folder that something outside of the project made from it; mount and path are what is packed\"},",
    "\"operation\":{\"type\":\"string\",\"description\":",
    "\"for pin: the kind of step (convert, cook, texture, ...) in place of the id, also before there is a workflow\"},",
    "\"stepId\":{\"type\":\"string\"},\"settings\":{\"type\":",
    "\"object\"}},\"required\":[\"action\"],\"additionalProperties\":false},\"minItems\":1}},",
    "\"required\":[\"project\",\"operations\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectItemsEditOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"applied\":{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},",
    "\"changes\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"problems\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]}",
    ",\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"applied\",\"revision\",\"problems\"]}",
    GUCEF_NULL
};

const char* const PackProjectCsvImportInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"description\":",
    "\"the revision the change is based on; it is refused when the project has another one\"},\"apply\":{\"type\":",
    "\"boolean\",\"description\":\"true changes the project, false gives a preview\",\"default\":false},\"file\":{",
    "\"type\":\"string\",\"description\":\"a path below a project folder of the host\"},\"text\":{\"type\":\"string\"",
    ",\"description\":\"the table itself, in place of a file\"},\"mode\":{\"type\":\"string\",\"enum\":[\"merge\",",
    "\"replace\"],\"default\":\"merge\"}},\"required\":[\"project\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectCsvImportOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"applied\":{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},",
    "\"changes\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"problems\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]}",
    ",\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}},\"missingItems\":{\"type\":\"array\",\"items\":{\"type\":\"string\"},",
    "\"description\":\"items that the table does not have and that stay\"},\"unknownColumns\":{\"type\":\"array\",",
    "\"items\":{\"type\":\"string\"}}},\"required\":[\"applied\",\"revision\",\"problems\"]}",
    GUCEF_NULL
};

const char* const PackProjectCsvExportInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"file\":{\"type\":",
    "\"string\",\"description\":\"writes the table to this path; none gives its text\"}},\"required\":[\"project\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectCsvExportOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"text\":{\"type\":\"string\"},\"file\":{\"type\":\"string\"},\"lines\":{",
    "\"type\":\"integer\",\"minimum\":0}},\"required\":[\"lines\"]}",
    GUCEF_NULL
};

const char* const PackProjectIndexImportInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"description\":",
    "\"the revision the change is based on; it is refused when the project has another one\"},\"apply\":{\"type\":",
    "\"boolean\",\"description\":\"true changes the project, false gives a preview\",\"default\":false},\"index\":{",
    "\"type\":\"string\",\"minLength\":1},\"pack\":{\"type\":\"string\",\"description\":\"the pack of the new items\"",
    "}},\"required\":[\"project\",\"index\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectIndexImportOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"applied\":{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},",
    "\"changes\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"problems\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]}",
    ",\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"applied\",\"revision\",\"problems\"]}",
    GUCEF_NULL
};

const char* const PackProjectReferencesInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"index\":{\"type\":",
    "\"string\"},\"variant\":{\"type\":\"string\"},\"problemsOnly\":{\"type\":\"boolean\"},\"cursor\":{\"type\":",
    "\"string\",\"description\":\"the cursor of the page before\"},\"limit\":{\"type\":\"integer\",\"description\":",
    "\"the most entries of a page\",\"minimum\":1,\"maximum\":500,\"default\":100}},\"required\":[\"project\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectReferencesOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"references\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},",
    "\"nextCursor\":{\"type\":\"string\"},\"problems\":{\"type\":\"array\",\"items\":{\"type\":\"object\",",
    "\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},\"code\":{\"type\":",
    "\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},\"variant\":{",
    "\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[\"severity\",",
    "\"code\",\"text\"]}},\"total\":{\"type\":\"integer\",\"minimum\":0}},\"required\":[\"references\"]}",
    GUCEF_NULL
};

const char* const PackProjectSuggestSourcesInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"items\":{\"type\":",
    "\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},\"limit\":{\"type\":\"integer\",\"description\":",
    "\"the most candidates of an item\",\"minimum\":1,\"maximum\":50,\"default\":5}},\"required\":[\"project\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectSuggestSourcesOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"items\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\"",
    ":{\"id\":{\"type\":\"string\",\"minLength\":1},\"candidates\":{\"type\":\"array\",\"items\":{\"type\":\"object\"",
    "}}},\"required\":[\"id\",\"candidates\"]}}},\"required\":[\"items\"]}",
    GUCEF_NULL
};

const char* const PackProjectSavedInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"description\":",
    "\"the revision the change is based on; it is refused when the project has another one\"},\"apply\":{\"type\":",
    "\"boolean\",\"description\":\"true changes the project, false gives a preview\",\"default\":false},\"action\":{",
    "\"type\":\"string\",\"enum\":[\"list\",\"add\",\"remove\"],\"default\":\"list\"},\"id\":{\"type\":\"string\"},",
    "\"mount\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"},\"note\":{\"type\":\"string\"},\"types\":{",
    "\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}}},\"required\":[\"project\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectSavedOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"saved\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"applied\":",
    "{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},\"problems\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},\"code\"",
    ":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"saved\"]}",
    GUCEF_NULL
};

const char* const PackProjectWorkflowUpdateInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"description\":",
    "\"the revision the change is based on; it is refused when the project has another one\"},\"apply\":{\"type\":",
    "\"boolean\",\"description\":\"true changes the project, false gives a preview\",\"default\":false},\"items\":{",
    "\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1},\"description\":\"none for all\"}},",
    "\"required\":[\"project\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectWorkflowUpdateOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"applied\":{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},",
    "\"changes\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"problems\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]}",
    ",\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"applied\",\"revision\",\"problems\"]}",
    GUCEF_NULL
};

const char* const PackProjectKeyCreateInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"revision\":{\"type\":",
    "\"string\",\"description\":",
    "\"the revision the change is based on; it is refused when the project has another one\"},\"apply\":{\"type\":",
    "\"boolean\",\"description\":\"true changes the project, false gives a preview\",\"default\":false},\"pack\":{",
    "\"type\":\"string\",\"minLength\":1},\"purpose\":{\"type\":\"string\",\"enum\":[\"signing\",\"content\",\"both\"",
    "],\"default\":\"both\"},\"signingKey\":{\"type\":\"string\",\"description\":",
    "\"the name of the signing key; none takes that of the pack or makes one from the project\"},\"contentKey\":{",
    "\"type\":\"string\",\"description\":",
    "\"the name of the content key; none takes that of the pack or makes one from the project\"},\"development\":{",
    "\"type\":\"boolean\",\"description\":\"a development key, which a release build refuses\",\"default\":true},",
    "\"reuse\":{\"type\":\"boolean\",\"description\":",
    "\"takes a key that is there under the name; else that is refused\",\"default\":false}},\"required\":[\"project\"",
    ",\"pack\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectKeyCreateOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"applied\":{\"type\":\"boolean\"},\"revision\":{\"type\":\"string\"},",
    "\"changes\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"keys\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\"},\"description\":\"purpose, name and public part of each key; never the key\"},\"problems\":",
    "{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[",
    "\"note\",\"warning\",\"error\"]},\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},",
    "\"itemId\":{\"type\":\"string\"},\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{",
    "\"type\":\"string\"}},\"required\":[\"severity\",\"code\",\"text\"]}}},\"required\":[\"applied\",\"revision\",",
    "\"problems\"]}",
    GUCEF_NULL
};

const char* const PlatformProfileListInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"with the profiles of this project\"},\"class\":{\"type\":\"string\"},\"includeBases\":{\"type\":\"boolean\"}},",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PlatformProfileListOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"profiles\":{\"type\":\"array\",\"items\":{\"type\":\"object\",",
    "\"properties\":{\"id\":{\"type\":\"string\",\"minLength\":1},\"displayName\":{\"type\":\"string\"},\"class\":{",
    "\"type\":\"string\"},\"tier\":{\"type\":\"string\"},\"year\":{\"type\":\"integer\",\"minimum\":0},",
    "\"authoringOnly\":{\"type\":\"boolean\"},\"engine\":{\"type\":\"string\"},\"extends\":{\"type\":\"string\"},",
    "\"isBase\":{\"type\":\"boolean\"},\"platforms\":{\"type\":\"array\",\"items\":{\"type\":\"string\"}},\"digest\":",
    "{\"type\":\"string\"},\"ofProject\":{\"type\":\"boolean\"}},\"required\":[\"id\"]}}},\"required\":[\"profiles\"]",
    "}",
    GUCEF_NULL
};

const char* const PlatformProfileGetInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"id\":{\"type\":\"string\",\"description\":\"a profile\"},\"project\":{",
    "\"type\":\"string\"},\"variant\":{\"type\":\"string\",\"description\":",
    "\"in place of an id: a variant of the project with its overrides\"}},\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PlatformProfileGetOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"id\":{\"type\":\"string\",\"minLength\":1},\"digest\":{\"type\":",
    "\"string\"},\"values\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"path\":{\"type\":",
    "\"string\",\"minLength\":1},\"layer\":{\"type\":\"string\"},\"origin\":{\"type\":\"string\"},\"source\":{",
    "\"type\":\"string\",\"enum\":[\"estimate\",\"source\",\"measured\"]},\"reference\":{\"type\":\"string\"}},",
    "\"required\":[\"path\"]}},\"profile\":{\"type\":\"object\"},\"problems\":{\"type\":\"array\",\"items\":{\"type\"",
    ":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},",
    "\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"id\"]}",
    GUCEF_NULL
};

const char* const PackProjectPlanInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"packs\":{\"type\":",
    "\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},\"variants\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"string\",\"minLength\":1},\"description\":\"selectors such as windows/*; none for all\"},\"items\":{\"type\":",
    "\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},\"locked\":{\"type\":\"boolean\"},\"release\":{",
    "\"type\":\"boolean\"},\"cursor\":{\"type\":\"string\",\"description\":\"the cursor of the page before\"},",
    "\"limit\":{\"type\":\"integer\",\"description\":\"the most entries of a page\",\"minimum\":1,\"maximum\":500,",
    "\"default\":100},\"steps\":{\"type\":\"boolean\",\"description\":\"false leaves the steps out\",\"default\":true",
    "}},\"required\":[\"project\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectPlanOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"revision\":{\"type\":\"string\"},\"steps\":{\"type\":\"array\",\"items\":",
    "{\"type\":\"object\"}},\"stepCounts\":{\"type\":\"object\"},\"outputs\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"object\"}},\"problems\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"severity\":{",
    "\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},\"code\":{\"type\":\"string\",\"minLength\":1},",
    "\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},\"variant\":{\"type\":\"string\"},\"place\":{",
    "\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[\"severity\",\"code\",\"text\"]}},",
    "\"problemCount\":{\"type\":\"integer\",\"description\":\"the problems that stop a build, over all pages\",",
    "\"minimum\":0},\"estimatedSize\":{\"type\":\"integer\",\"minimum\":0},\"nextCursor\":{\"type\":\"string\"},",
    "\"warningCount\":{\"type\":\"integer\",\"minimum\":0}},\"required\":[\"steps\",\"outputs\",\"problems\",",
    "\"problemCount\"]}",
    GUCEF_NULL
};

const char* const PackProjectFlowInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"item\":{\"type\":",
    "\"string\",\"minLength\":1},\"variants\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1},",
    "\"description\":\"selectors such as windows/*; none for all\"},\"picture\":{\"type\":\"string\",\"description\":",
    "\"writes a PNG to this path\"},\"withPicture\":{\"type\":\"boolean\",\"default\":false,\"description\":",
    "\"gives the PNG in the answer\"}},\"required\":[\"project\",\"item\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectFlowOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"item\":{\"type\":\"string\",\"minLength\":1},\"nodes\":{\"type\":",
    "\"array\",\"items\":{\"type\":\"object\"}},\"connections\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},",
    "\"picture\":{\"type\":\"string\"},\"diagram\":{\"type\":\"object\",\"description\":",
    "\"the moved nodes and the notes of the project\"},\"problems\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},\"code\"",
    ":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}},\"pictureSize\":{\"type\":\"array\",\"items\":{\"type\":\"integer\",",
    "\"minimum\":0}},\"pictureData\":{\"type\":\"string\",\"description\":\"the PNG as base64\"}},",
    "\"required\":[\"item\",\"nodes\",\"connections\"]}",
    GUCEF_NULL
};

const char* const PackProjectTreeInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"pack\":{\"type\":",
    "\"string\",\"minLength\":1},\"variant\":{\"type\":\"string\",\"minLength\":1},\"cursor\":{\"type\":\"string\",",
    "\"description\":\"the cursor of the page before\"},\"limit\":{\"type\":\"integer\",\"description\":",
    "\"the most entries of a page\",\"minimum\":1,\"maximum\":500,\"default\":100},\"record\":{\"type\":\"string\",",
    "\"description\":\"a build record: marks what was added, changed or is missing in the finished pack\"}},",
    "\"required\":[\"project\",\"pack\",\"variant\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectTreeOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"entries\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},",
    "\"nextCursor\":{\"type\":\"string\"},\"total\":{\"type\":\"integer\",\"minimum\":0},\"size\":{\"type\":",
    "\"integer\",\"minimum\":0},\"dependenciesKnown\":{\"type\":\"boolean\"},\"marks\":{\"type\":\"object\",",
    "\"description\":\"the number of entries per mark\"},\"problems\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"object\",\"properties\":{\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},\"code\"",
    ":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},",
    "\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[",
    "\"severity\",\"code\",\"text\"]}}},\"required\":[\"entries\"]}",
    GUCEF_NULL
};

const char* const PackProjectBuildInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"packs\":{\"type\":",
    "\"array\",\"items\":{\"type\":\"string\",\"minLength\":1}},\"variants\":{\"type\":\"array\",\"items\":{\"type\":",
    "\"string\",\"minLength\":1},\"description\":\"selectors such as windows/*; none for all\"},\"output\":{\"type\":",
    "\"string\",\"description\":\"a folder below the output folder of the host\"},\"locked\":{\"type\":\"boolean\"},",
    "\"release\":{\"type\":\"boolean\"},\"dryRun\":{\"type\":\"boolean\"},\"items\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"string\",\"minLength\":1},\"description\":\"makes the results of these items and no pack\"},\"steps\"",
    ":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1},\"description\":",
    "\"makes the results of these steps of the plan and no pack\"},\"threads\":{\"type\":\"integer\",\"minimum\":1,",
    "\"maximum\":256}},\"required\":[\"project\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectBuildOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"outputs\":{\"type\":\"array\",\"items\":{\"type\":\"object\",",
    "\"properties\":{\"pack\":{\"type\":\"string\",\"minLength\":1},\"variant\":{\"type\":\"string\",\"minLength\":1}",
    ",\"success\":{\"type\":\"boolean\"},\"files\":{\"type\":\"array\",\"items\":{\"type\":\"string\",\"minLength\":1",
    "}},\"record\":{\"type\":\"string\"},\"packedSize\":{\"type\":\"integer\",\"minimum\":0}},\"required\":[\"pack\",",
    "\"variant\",\"success\"]}},\"problems\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{",
    "\"severity\":{\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},\"code\":{\"type\":\"string\",",
    "\"minLength\":1},\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},\"variant\":{\"type\":",
    "\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[\"severity\",\"code\",",
    "\"text\"]}},\"problemCount\":{\"type\":\"integer\",\"description\":",
    "\"the problems that stop a build, over all pages\",\"minimum\":0},\"steps\":{\"type\":\"array\",\"items\":{",
    "\"type\":\"object\"},\"description\":\"the steps that ran or failed\"},\"cancelled\":{\"type\":\"boolean\"},",
    "\"warningCount\":{\"type\":\"integer\",\"minimum\":0}},\"required\":[\"outputs\",\"problems\",\"problemCount\"]}",
    GUCEF_NULL
};

const char* const PackProjectVerifyInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"record\":{\"type\":",
    "\"string\",\"description\":\"the build record of the output\"}},\"required\":[\"project\",\"record\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectVerifyOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"success\":{\"type\":\"boolean\"},\"entryCount\":{\"type\":\"integer\",",
    "\"minimum\":0},\"problems\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"severity\":{",
    "\"type\":\"string\",\"enum\":[\"note\",\"warning\",\"error\"]},\"code\":{\"type\":\"string\",\"minLength\":1},",
    "\"text\":{\"type\":\"string\"},\"itemId\":{\"type\":\"string\"},\"variant\":{\"type\":\"string\"},\"place\":{",
    "\"type\":\"string\"},\"path\":{\"type\":\"string\"}},\"required\":[\"severity\",\"code\",\"text\"]}},\"files\":{",
    "\"type\":\"array\",\"items\":{\"type\":\"string\"}}},\"required\":[\"success\",\"problems\"]}",
    GUCEF_NULL
};

const char* const PackProjectPublishInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":\"the project:",
    " a path below a project folder of the host, or its name\",\"minLength\":1},\"packs\":{\"type\":\"array\",",
    "\"items\":{\"type\":\"string\",\"minLength\":1}},\"variants\":{\"type\":\"array\",\"items\":{\"type\":\"string\",",
    "\"minLength\":1},\"description\":\"selectors such as windows/*; none for all\"},\"output\":{\"type\":\"string\",",
    "\"description\":\"the folder below the output folder of the host that the packs were built in\"},",
    "\"replace\":{\"type\":\"boolean\",\"description\":\"true replaces files in the asset store that differ and ke",
    "eps them as the previous generation; without it a difference refuses the publication\",\"default\":",
    "false},\"restore\":{\"type\":\"boolean\",\"description\":\"true puts the previous generation back; the present one takes its place\"},\"dryRun\":{\"type\":\"boolean\",\"description\":\"true compares and writes nothing\"}},\"required\":",
    "[\"project\"],\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectPublishOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"summary\":{\"type\":\"string\"},",
    "\"publication\":{\"type\":\"string\",\"description\":",
    "\"the folder of the project in the storage location\"},\"published\":{\"type\":\"boolean\",\"description\":",
    "\"whether anything was written\"},\"outputs\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{",
    "\"pack\":{\"type\":\"string\",\"minLength\":1},\"variant\":{\"type\":\"string\",\"minLength\":1},\"success\":{\"type\":",
    "\"boolean\"},\"file\":{\"type\":\"string\"},\"packedSize\":{\"type\":\"integer\",\"minimum\":0},\"development\":{",
    "\"type\":\"boolean\"}},\"required\":[\"pack\",\"variant\",\"success\"]}},\"counts\":{\"type\":\"object\",",
    "\"description\":\"the number of files that are new, same, differs or surplus\"},\"files\":{\"type\":\"array\",",
    "\"items\":{\"type\":\"object\"},\"description\":\"those that are not the same,",
    " with their path below the folder of the project and their state\"},\"previous\":{\"type\":\"string\",",
    "\"description\":\"the folder with the files that were replaced\"},\"cancelled\":{\"type\":\"boolean\"},",
    "\"problems\":{\"type\":\"array\",\"items\":{\"type\":\"object\",\"properties\":{\"severity\":{\"type\":\"string\",",
    "\"enum\":[\"note\",\"warning\",\"error\"]},\"code\":{\"type\":\"string\",\"minLength\":1},\"text\":{\"type\":\"string\"},",
    "\"itemId\":{\"type\":\"string\"},\"variant\":{\"type\":\"string\"},\"place\":{\"type\":\"string\"},\"path\":{\"type\":",
    "\"string\"}},\"required\":[\"severity\",\"code\",\"text\"]}},\"problemCount\":{\"type\":\"integer\",\"minimum\":0},",
    "\"warningCount\":{\"type\":\"integer\",\"minimum\":0}},\"required\":[\"outputs\",\"problems\",\"problemCount\"]}",
    GUCEF_NULL
};

const char* const PackProjectRecordsInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"record\":{\"type\":",
    "\"string\",\"description\":\"gives this record; none lists the records\"},\"cursor\":{\"type\":\"string\",",
    "\"description\":\"the cursor of the page before\"},\"limit\":{\"type\":\"integer\",\"description\":",
    "\"the most entries of a page\",\"minimum\":1,\"maximum\":500,\"default\":100}},\"required\":[\"project\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectRecordsOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"records\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},\"record\"",
    ":{\"type\":\"object\"},\"nextCursor\":{\"type\":\"string\"}},\"required\":[\"records\"]}",
    GUCEF_NULL
};

const char* const PackProjectCompareInput[] =
{
    "{\"type\":\"object\",\"properties\":{\"project\":{\"type\":\"string\",\"description\":",
    "\"the project: a path below a project folder of the host, or its name\",\"minLength\":1},\"first\":{\"type\":",
    "\"string\",\"minLength\":1},\"second\":{\"type\":\"string\",\"minLength\":1},\"kind\":{\"type\":\"string\",",
    "\"enum\":[\"record\",\"profile\"],\"default\":\"record\"}},\"required\":[\"project\",\"first\",\"second\"],",
    "\"additionalProperties\":false}",
    GUCEF_NULL
};

const char* const PackProjectCompareOutput[] =
{
    "{\"type\":\"object\",\"properties\":{\"differences\":{\"type\":\"array\",\"items\":{\"type\":\"object\"}},",
    "\"sizes\":{\"type\":\"object\"},\"rates\":{\"type\":\"object\"}},\"required\":[\"differences\"]}",
    GUCEF_NULL
};

/** A table set up with aggregate initialisation: the schemas of an operation */
struct SOperationSchemas
{
    const char* operation;
    const char* const* input;
    const char* const* output;
};

const SOperationSchemas OperationSchemas[] =
{
    { "packproject_list", PackProjectListInput, PackProjectListOutput },
    { "packproject_get", PackProjectGetInput, PackProjectGetOutput },
    { "packproject_create", PackProjectCreateInput, PackProjectCreateOutput },
    { "packproject_edit", PackProjectEditInput, PackProjectEditOutput },
    { "packproject_items", PackProjectItemsInput, PackProjectItemsOutput },
    { "packproject_items_edit", PackProjectItemsEditInput, PackProjectItemsEditOutput },
    { "packproject_csv_import", PackProjectCsvImportInput, PackProjectCsvImportOutput },
    { "packproject_csv_export", PackProjectCsvExportInput, PackProjectCsvExportOutput },
    { "packproject_index_import", PackProjectIndexImportInput, PackProjectIndexImportOutput },
    { "packproject_references", PackProjectReferencesInput, PackProjectReferencesOutput },
    { "packproject_suggest_sources", PackProjectSuggestSourcesInput, PackProjectSuggestSourcesOutput },
    { "packproject_saved", PackProjectSavedInput, PackProjectSavedOutput },
    { "packproject_workflow_update", PackProjectWorkflowUpdateInput, PackProjectWorkflowUpdateOutput },
    { "packproject_key_create", PackProjectKeyCreateInput, PackProjectKeyCreateOutput },
    { "platformprofile_list", PlatformProfileListInput, PlatformProfileListOutput },
    { "platformprofile_get", PlatformProfileGetInput, PlatformProfileGetOutput },
    { "packproject_plan", PackProjectPlanInput, PackProjectPlanOutput },
    { "packproject_flow", PackProjectFlowInput, PackProjectFlowOutput },
    { "packproject_tree", PackProjectTreeInput, PackProjectTreeOutput },
    { "packproject_build", PackProjectBuildInput, PackProjectBuildOutput },
    { "packproject_verify", PackProjectVerifyInput, PackProjectVerifyOutput },
    { "packproject_publish", PackProjectPublishInput, PackProjectPublishOutput },
    { "packproject_records", PackProjectRecordsInput, PackProjectRecordsOutput },
    { "packproject_compare", PackProjectCompareInput, PackProjectCompareOutput }
};

const UInt32 OperationCount = sizeof( OperationSchemas ) / sizeof( OperationSchemas[ 0 ] );

const SOperationSchemas*
FindOperation( const CORE::CString& operation )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<OperationCount; ++i )
        if ( operation == OperationSchemas[ i ].operation )
            return &OperationSchemas[ i ];
    return GUCEF_NULL;
}

/** The text of a table of lines */
CORE::CString
JoinLines( const char* const* lines )
{GUCEF_TRACE;

    CORE::CString text;
    for ( ; GUCEF_NULL != *lines; ++lines )
        text += *lines;
    return text;
}

/** Reads the text of a schema with the JSON codec */
bool
ParseSchema( const CORE::CString& text, CORE::CDataNode& schema )
{GUCEF_TRACE;

    return COM::CJsonRpcEndpoint::ParseJsonText( text, schema );
}

}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectToolSchemas::BuildInputSchema( const CORE::CString& operation, CORE::CDataNode& schema )
{GUCEF_TRACE;

    const SOperationSchemas* entry = FindOperation( operation );
    return GUCEF_NULL != entry && ParseSchema( JoinLines( entry->input ), schema );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPackProjectToolSchemas::BuildOutputSchema( const CORE::CString& operation, CORE::CDataNode& schema )
{GUCEF_TRACE;

    const SOperationSchemas* entry = FindOperation( operation );
    return GUCEF_NULL != entry && ParseSchema( JoinLines( entry->output ), schema );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
