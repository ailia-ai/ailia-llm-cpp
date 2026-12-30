/**
 * \~japanese
 * @file ailia_llm.h
 * @brief LLM推論ライブラリ
 * @copyright AXELL CORPORATION, ailia Inc.
 * @date 2026/11/07
 *
 * \~english
 * @file ailia_llm.h
 * @brief LLM inference library
 * @copyright AXELL CORPORATION, ailia Inc.
 * @date November 7, 2026
 */

#ifndef INCLUDED_AILIA_LLM
#define INCLUDED_AILIA_LLM

#include <wchar.h>

#if defined(_WIN64) || defined(_M_X64) || defined(__amd64__) || defined(__x86_64__) || defined(__APPLE__) || \
	defined(__ANDROID__) || defined(ANDROID) || defined(__linux__) || defined(NN_NINTENDO_SDK)
#define AILIA_LLM_API
#else
#define AILIA_LLM_API __stdcall
#endif

/****************************************************************
 * ライブラリ状態定義
 **/

/**
 * \~japanese
 * @def AILIA_LLM_STATUS_SUCCESS
 * @brief 成功
 *
 * \~english
 * @def AILIA_LLM_STATUS_SUCCESS
 * @brief Successful
 */
#define AILIA_LLM_STATUS_SUCCESS (0)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_INVALID_ARGUMENT
 * @brief 引数が不正
 * @remark API呼び出し時の引数を確認してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_INVALID_ARGUMENT
 * @brief Incorrect argument
 * @remark Please check argument of called API.
 */
#define AILIA_LLM_STATUS_INVALID_ARGUMENT (-1)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_ERROR_FILE_API
 * @brief ファイルアクセスに失敗した
 * @remark 指定したパスのファイルが存在するか、権限を確認してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_ERROR_FILE_API
 * @brief File access failed.
 * @remark Please check file is exist or not, and check access permission.
 */
#define AILIA_LLM_STATUS_ERROR_FILE_API (-2)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_INVALID_VERSION
 * @brief 構造体バージョンが不正
 * @remark API呼び出し時に指定した構造体バージョンを確認し、正しい構造体バージョンを指定してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_INVALID_VERSION
 * @brief Incorrect struct version
 * @remark Please check struct version that passed with API and please pass correct struct version.
 */
#define AILIA_LLM_STATUS_INVALID_VERSION (-3)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_BROKEN
 * @brief 壊れたファイルが渡された
 * @remark モデルファイルが破損していないかを確認し、正常なモデルを渡してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_BROKEN
 * @brief A corrupt file was passed.
 * @remark Please check model file are correct or not, and please pass correct model.
 */
#define AILIA_LLM_STATUS_BROKEN (-4)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_MEMORY_INSUFFICIENT
 * @brief メモリが不足している
 * @remark メインメモリやVRAMの空き容量を確保してからAPIを呼び出してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_MEMORY_INSUFFICIENT
 * @brief Insufficient memory
 * @remark Please check usage of main memory and VRAM. And please call API after free memory.
 */
#define AILIA_LLM_STATUS_MEMORY_INSUFFICIENT (-5)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_THREAD_ERROR
 * @brief スレッドの作成に失敗した
 * @remark スレッド数などシステムリソースを確認し、リソースを開放してからAPIを呼び出してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_THREAD_ERROR
 * @brief Thread creation failed.
 * @remark Please check usage of system resource (e.g. thread). And please call API after release system  resources.
 */
#define AILIA_LLM_STATUS_THREAD_ERROR (-6)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_INVALID_STATE
 * @brief 内部状態が不正
 * @remark APIドキュメントを確認し、呼び出し手順が正しいかどうかを確認してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_INVALID_STATE
 * @brief The internal status is incorrect.
 * @remark Please check API document and API call steps.
 */
#define AILIA_LLM_STATUS_INVALID_STATE (-7)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_CONTEXT_FULL
 * @brief コンテキスト長を超えました
 * @remark SetPromptに与えるコンテキスト長を削減してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_CONTEXT_FULL
 * @brief Exceeded the context length.
 * @remark Please reduce the context length given to SetPrompt.
 */
#define AILIA_LLM_STATUS_CONTEXT_FULL (-8)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_ERROR_BUFFER_API
 * @brief バッファの読み込みに失敗した
 * @remark バッファの形式やサイズが正しいことを確認してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_ERROR_BUFFER_API
 * @brief Buffer read failed.
 * @remark Please check that the buffer format and size are correct.
 */
#define AILIA_LLM_STATUS_ERROR_BUFFER_API (-9)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_PARSE_ERROR
 * @brief 生成テキストの解析に失敗した
 * @remark
 * モデルの出力がチャットテンプレートのツール呼び出し構文と一致しませんでした。生成時と同じツール定義（ailiaLLMSetTools）と
 * Thinking設定で解析しているか、テキストが生成完了までの全文であるかを確認してください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_PARSE_ERROR
 * @brief Failed to parse the generated text.
 * @remark
 * The model output did not match the tool call syntax of the chat template. Please check that the same tool
 * definitions (ailiaLLMSetTools) and thinking setting as used for the generation are set, and that the text is
 * the complete output of the generation.
 */
#define AILIA_LLM_STATUS_PARSE_ERROR (-10)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_UNIMPLEMENTED
 * @brief 未実装
 * @remark
 * 指定した環境では未実装な機能が呼び出されました。エラー内容をドキュメント記載のサポート窓口までお問い合わせください。
 *
 * \~english
 * @def AILIA_LLM_STATUS_UNIMPLEMENTED
 * @brief Unimplemented error
 * @remark The called API are not available on current environment. Please contact support desk that described on
 * document.
 */
#define AILIA_LLM_STATUS_UNIMPLEMENTED (-15)
/**
 * \~japanese
 * @def AILIA_LLM_STATUS_OTHER_ERROR
 * @brief 不明なエラー
 * @remark その他のエラーが発生しました。
 *
 * \~english
 * @def AILIA_LLM_STATUS_OTHER_ERROR
 * @brief Unknown error
 * @remark The misc error has been occurred.
 */
#define AILIA_LLM_STATUS_OTHER_ERROR (-128)

/****************************************************************
 * チャットメッセージ
 **/

typedef struct _AILIALLMChatMessage {
    /**
     * @brief Represent the role. (system, user, assistant, tool)
     *        "tool" holds a tool result for tool use, see ailiaLLMSetTools.
     */
    const char *role;
    /**
     * @brief Represent the content of the message.
     *        For role "tool" the content is the tool result, see ailiaLLMSetTools.
     */
    const char *content;
} AILIALLMChatMessage;

/****************************************************************
 * マルチモーダル画像/音声データ
 **/

/**
 * \~japanese
 * @brief マルチモーダル用の画像・音声データ構造体。音声には音声対応プロジェクタが必要です。
 *        画像はファイルパス、エンコード済みバッファ（JPG、PNG等）、またはRaw RGBデータから読み込み可能です。
 *        エンコード済みバッファの対応フォーマットはJPG、PNG、TGA、BMP、PSD、GIF、HDR、PICです。
 * \~english
 * @brief Image/audio data for multimodal processing. Audio requires an audio-capable projector.
 *        Images can be loaded from file path, encoded buffer (JPG, PNG, etc.), or raw RGB data.
 *        Supported encoded buffer formats are JPG, PNG, TGA, BMP, PSD, GIF, HDR, and PIC.
 */
typedef struct _AILIALLMMediaData {
    /**
     * \~japanese
     * @brief メディアタイプ（image, audio）。audioには音声対応mmprojが必要です。
     * \~english
     * @brief Media type (image, audio). Audio requires an audio-capable mmproj.
     */
    const char *media_type;
    /**
     * \~japanese
     * @brief メディアファイルへのパス（UTF-8）。dataが指定されている場合は無視されます。
     * \~english
     * @brief Path to the media file (UTF-8). Ignored if data is provided.
     */
    const char *file_path;
    /**
     * \~japanese
     * @brief オプション：バッファからのメディアデータ（file_pathの代替）。
     *        width/heightが0の場合はエンコード済みファイルバッファ（JPG、PNG等）として扱われます。
     *        width/heightが指定されている場合はRaw RGBデータ（width * height * 3バイト）として扱われます。
     *        audioではWAV/MP3/FLACファイルバッファを指定し、width/heightは0にします。Raw PCMは未対応です。
     * \~english
     * @brief Optional: Media data from buffer (alternative to file_path).
     *        If width/height are 0, treated as encoded file buffer (JPG, PNG, etc.).
     *        If width/height are specified, treated as raw RGB data (width * height * 3 bytes).
     *        For audio, use an encoded WAV/MP3/FLAC buffer with width/height=0. Raw PCM is unsupported.
     */
    const unsigned char *data;
    /**
     * \~japanese
     * @brief バッファのサイズ（dataパラメータと共に使用）
     * \~english
     * @brief Size of the buffer (used with data parameter)
     */
    unsigned int data_size;
    /**
     * \~japanese
     * @brief 画像の幅（ピクセル）。Raw RGBデータの場合のみ指定。エンコード済みバッファの場合は0を指定。
     * \~english
     * @brief Width for images (pixels). Only specify for raw RGB data. Set to 0 for encoded buffer.
     */
    unsigned int width;
    /**
     * \~japanese
     * @brief 画像の高さ（ピクセル）。Raw RGBデータの場合のみ指定。エンコード済みバッファの場合は0を指定。
     * \~english
     * @brief Height for images (pixels). Only specify for raw RGB data. Set to 0 for encoded buffer.
     */
    unsigned int height;
} AILIALLMMediaData;

/**
 * \~japanese
 * @brief マルチモーダル対応チャットメッセージ
 * \~english
 * @brief Multimodal chat message with media attachments
 */
typedef struct _AILIALLMMultimodalChatMessage {
    /**
     * @brief Represent the role. (system, user, assistant, tool)
     *        "tool" holds a tool result for tool use, see ailiaLLMSetTools.
     */
    const char *role;
    /**
     * @brief Represent the content of the message. Use <__media__> placeholder for media.
     */
    const char *content;
    /**
     * @brief Array of media data (images, audio) referenced by <__media__> markers
     */
    const AILIALLMMediaData *media_data;
    /**
     * @brief Number of media items in media_data array
     */
    unsigned int media_count;
} AILIALLMMultimodalChatMessage;

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************
 * LLMオブジェクトのインスタンス
 **/

struct AILIALLM;

/****************************************************************
 * LLM API
 **/

/**
 * \~japanese
 * @brief 利用可能な計算環境（CPU、GPU、HTP (QNN)、Neuron Adapter、Neutron）の数を取得します。
 * @param env_count 計算環境情報の数の格納先
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Gets the number of available compute backends (CPU, GPU, HTP (QNN), Neuron Adapter, Neutron).
 * @param env_count The storage location of the number of computational environment information
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 */
AILIA_LLM_API int ailiaLLMGetBackendCount(unsigned int* env_count);

/**
 * \~japanese
 * @brief 指定したインデックスの計算環境名を取得します。
 * @param env 計算環境名の格納先（ライブラリがロードされている間有効）
 * @param env_idx 計算環境情報のインデックス(0～ ailiaLLMGetBackendCount() -1)
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Gets the compute backend name at the specified index.
 * @param env Storage for the environment name (valid while the library remains loaded)
 * @param env_idx The index of the computational environment information (0 to  ailiaLLMGetBackendCount() -1)
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 */
AILIA_LLM_API int ailiaLLMGetBackendName(const char** env, unsigned int env_idx);

/**
 * \~japanese
 * @brief 指定した計算環境のデバイス名を取得します。
 * @param name デバイス名の格納先（ライブラリがロードされている間有効）
 * @param env_idx ailiaLLMGetBackendCount() で列挙したインデックス
 * @return 成功時は AILIA_LLM_STATUS_SUCCESS。
 *
 * \~english
 * @brief Gets the device name for a computational environment.
 * @param name Storage for the device name (valid while the library remains loaded)
 * @param env_idx Index enumerated by ailiaLLMGetBackendCount()
 * @return AILIA_LLM_STATUS_SUCCESS on success.
 */
AILIA_LLM_API int ailiaLLMGetBackendDeviceName(const char** name, unsigned int env_idx);

/**
 * \~japanese
 * @brief モデルを開く前に、このインスタンスが使用するバックエンドを選択します。
 * @param llm LLMインスタンス
 * @param backend_idx ailiaLLMGetBackendCount/Nameで列挙したデバイスのインデックス
 * @return 成功時はAILIA_LLM_STATUS_SUCCESS。モデルを開いた後はAILIA_LLM_STATUS_INVALID_STATE。
 * @details 未指定の場合はモデル形式から自動選択します。明示的に選ぶ場合は、
 *   GGUF に CPU/GPU、.qnn に HTP (QNN)、.neuron に Neuron Adapter を指定します。
 *   Linux ARM64 の NXP i.MX95 では、Gemma 4 E2B IT / E4B IT の Q4_K_M GGUF に Neutron を指定できます。
 *   Neutron は自動選択されません。
 *   切り替えるには新しいインスタンスでモデルを開き直してください。
 *
 * \~english
 * @brief Selects the backend for this instance before opening a model.
 * @param llm LLM instance
 * @param backend_idx Device index returned by ailiaLLMGetBackendCount/Name
 * @return AILIA_LLM_STATUS_SUCCESS on success, or AILIA_LLM_STATUS_INVALID_STATE after a model is opened.
 * @details Without a selection, the model format selects the backend automatically.
 *   For explicit selection, use CPU/GPU for GGUF, HTP (QNN) for .qnn,
 *   and Neuron Adapter for .neuron. On Linux ARM64 with NXP i.MX95, Neutron can be selected
 *   for Gemma 4 E2B IT and E4B IT Q4_K_M GGUF models. Neutron is never selected automatically.
 *   Reopen the model in a new instance to switch.
 */
AILIA_LLM_API int ailiaLLMSetBackend(struct AILIALLM* llm, unsigned int backend_idx);

/**
 * \~japanese
 * @brief モデルを開く前にCPUスレッド数を設定します。
 * @param llm LLMインスタンス
 * @param n_threads スレッド数（0は自動設定）。
 * @return 成功時はAILIA_LLM_STATUS_SUCCESS。モデルを開いた後はAILIA_LLM_STATUS_INVALID_STATE。
 * @details 未指定の場合も0として扱います。Androidでは高効率コア（高性能側のbig/prime）の数を使用します。
 * 取得できない場合は既存のコア数判定を使用します。本体のDecode/Prefill、assistant、VLM/ALMのCPU推論スレッド数に同じ値を使用します。
 *
 * \~english
 * @brief Sets the CPU thread count before opening the model.
 * @param llm LLM instance
 * @param n_threads Thread count (0 selects automatically).
 * @return AILIA_LLM_STATUS_SUCCESS on success, or AILIA_LLM_STATUS_INVALID_STATE after a model is opened.
 * @details The default is 0 when this API is not called. On Android, automatic selection uses the number of performance (big/prime) cores.
 * If topology is unavailable, the existing core-count heuristic is used. Target decode/prefill, assistant and VLM/ALM CPU inference threads share this value.
 */
AILIA_LLM_API int ailiaLLMSetNumThreads(struct AILIALLM* llm, unsigned int n_threads);

/**
 * \~japanese
 * @brief GGUF の既定のメモリ設定を使用します。
 * \~english
 * @brief Use the default GGUF memory settings.
 */
#define AILIA_LLM_MEMORY_MODE_DEFAULT (0)

/**
 * \~japanese
 * @brief GGUF の CPU 重みの再配置を無効にします。
 * \~english
 * @brief Disable CPU weight repacking for GGUF models.
 */
#define AILIA_LLM_MEMORY_MODE_LOW (1)

/**
 * \~japanese
 * @brief メモリモードを設定します。
 * @param llm LLMインスタンス
 * @param mode AILIA_LLM_MEMORY_MODE_DEFAULT（既定）または AILIA_LLM_MEMORY_MODE_LOW
 * @return 成功時は AILIA_LLM_STATUS_SUCCESS。引数が不正な場合は AILIA_LLM_STATUS_INVALID_ARGUMENT、
 * モデルを開いた後は AILIA_LLM_STATUS_INVALID_STATE。
 * @details ailiaLLMCreate でインスタンスを作成した後、モデルを開く前に呼び出してください。
 * LOW は GGUF 本体と MTP アシスタントの CPU 重みの再配置を無効にし、追加メモリを抑えます。
 * 推論速度や生成結果が変わる場合があります。QNN、Neuron、マルチモーダルプロジェクタには影響しません。
 *
 * \~english
 * @brief Sets the memory mode.
 * @param llm LLM instance
 * @param mode AILIA_LLM_MEMORY_MODE_DEFAULT (default) or AILIA_LLM_MEMORY_MODE_LOW
 * @return AILIA_LLM_STATUS_SUCCESS on success, AILIA_LLM_STATUS_INVALID_ARGUMENT for invalid arguments,
 * or AILIA_LLM_STATUS_INVALID_STATE if a model is already open.
 * @details Call this function after ailiaLLMCreate and before opening the model.
 * LOW disables CPU weight repacking for the GGUF target and MTP assistant to reduce memory use.
 * Speed and generated tokens may change. QNN, Neuron and multimodal projectors are unaffected.
 */
AILIA_LLM_API int ailiaLLMSetMemoryMode(struct AILIALLM* llm, unsigned int mode);

/**
 * \~japanese
 * @brief LLMオブジェクトを作成します。
 * @param llm LLMオブジェクトポインタへのポインタ
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   LLMオブジェクトを作成します。
 * @remark
 *   QNNを使用する場合は、この関数を呼び出したスレッドでailiaLLMDestroyを呼び出してLLMオブジェクトを破棄してください。
 *
 * \~english
 * @brief Creates a LLM instance.
 * @param llm A pointer to the LLM instance pointer
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Creates a LLM instance.
 * @remark
 *   When using QNN, the LLM instance must be destroyed by calling ailiaLLMDestroy on the same thread that called this function.
 */
AILIA_LLM_API int ailiaLLMCreate(struct AILIALLM** llm);

/**
 * \~japanese
 * @brief モデルファイルを読み込みます。
 * @param llm LLMオブジェクトポインタへのポインタ
 * @param path GGUF、ailia QNN（.qnn）、または MediaTek Neuron Adapter（.neuron）モデルのパス
 * @param n_ctx コンテキスト長（0でモデルのデフォルト）
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   バックエンド未選択なら、GGUFはCPU/GPU、.qnnはHTP、.neuronはMediaTek NPUで実行します。
 *   GGUFをNXP i.MX95のNPUで実行するには、先にailiaLLMSetBackendでNeutronを選択します。
 *   Neutronではn_ctx=0で8192トークン、正の値で指定した長さを使用します。
 *   明示選択した場合はバックエンドとモデル形式の一致が必要です。
 *   .qnnまたは.neuronでn_ctx=0を指定すると、パッケージのコンテキスト長を使用します。
 *   1つのLLMオブジェクトで開けるモデルは1つです。読込済みのオブジェクトで再度呼び出すと
 *   \ref AILIA_LLM_STATUS_INVALID_STATE を返し、読込済みのモデルはそのまま使用できます。
 *   別のモデルを開く場合は、ailiaLLMDestroyの後にailiaLLMCreateからやり直してください。
 *
 * \~english
 * @brief Open model file.
 * @param llm A pointer to the LLM instance pointer
 * @param path Path to a GGUF, ailia QNN (.qnn), or MediaTek Neuron Adapter (.neuron) model
 * @param n_ctx Context length for model (0 is model default)
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   By default, GGUF uses CPU/GPU, .qnn uses HTP, and .neuron uses the MediaTek NPU.
 *   To run a GGUF on the NXP i.MX95 NPU, select Neutron with ailiaLLMSetBackend first.
 *   Neutron uses 8192 tokens for n_ctx=0 or the requested length for a positive n_ctx.
 *   An explicit backend selection must match the model format.
 *   For .qnn and .neuron, n_ctx=0 uses the context length stored in the package.
 *   An LLM instance opens one model. Calling this again on an instance with an
 *   open model returns \ref AILIA_LLM_STATUS_INVALID_STATE and keeps that model
 *   usable. To open another model, destroy the instance and create a new one.
 */
AILIA_LLM_API int ailiaLLMOpenModelFileA(struct AILIALLM* llm, const char *path, unsigned int n_ctx);
AILIA_LLM_API int ailiaLLMOpenModelFileW(struct AILIALLM* llm, const wchar_t *path, unsigned int n_ctx);

/**
 * \~japanese
 * @brief MTP アシスタントを開き、ドラフトトークンの生成と検証を有効にします。
 * @param llm LLMオブジェクト
 * @param path 本体に対応する MTP アシスタントのパス。GGUF、QNN（.qnn）、Neuron Adapter（.neuron）の
 *   いずれかを本体に合わせて指定します（A: UTF-8、W: UTF-16）。
 * @param n_draft ドラフトトークン数（1以上）。QNN では 1〜3 を指定します。
 *   Neuron Adapter ではパッケージに応じた上限（最大3）まで使用します。
 * @details 本体を開いた後、プロンプト設定前に一度呼び出します。
 * GGUF、QNN、Neuron Adapter の Gemma 4 モデルで利用できます。QNN と Neuron Adapter では
 * MTP 対応の本体パッケージが必要です。本体モデルはアシスタントが提案したトークンを検証します。
 * 本体とアシスタントの両方に同じ反復ペナルティとサンプリング設定を適用します。
 * \~english
 * @brief Open an MTP assistant and enable draft/target verification decoding.
 * @param llm LLM instance
 * @param path Path to the matching MTP assistant in the target's format
 *   (GGUF, QNN .qnn, or Neuron Adapter .neuron). A takes UTF-8 and W takes UTF-16.
 * @param n_draft Number of draft tokens (at least 1). For QNN, specify 1–3.
 *   Neuron Adapter caps the count at the package limit, up to 3.
 * @details Call once after opening the target and before setting a prompt.
 * Supports Gemma 4 models in GGUF, QNN, and Neuron Adapter formats.
 * QNN and Neuron Adapter require an MTP-capable target package.
 * The target model verifies the tokens proposed by the assistant.
 * Both models use the same repetition penalty and sampling settings.
 */
AILIA_LLM_API int ailiaLLMOpenMtpModelFileA(struct AILIALLM* llm, const char *path, unsigned int n_draft);
AILIA_LLM_API int ailiaLLMOpenMtpModelFileW(struct AILIALLM* llm, const wchar_t *path, unsigned int n_draft);


/**
 * \~japanese
 * @brief コンテキストの長さを取得します。
 * @param llm   LLMオブジェクトポインタ
 * @param context_size  コンテキストの長さ
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Gets the size of context.
 * @param llm   A LLM instance pointer
 * @param context_size  The length of context
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 */
AILIA_LLM_API int ailiaLLMGetContextSize(struct AILIALLM* llm, unsigned int *context_size);

/**
 * \~japanese
 * @brief サンプリングのパラメータを設定します。
 * @param llm LLMオブジェクトポインタへのポインタ
 * @param top_k サンプリングする確率値の上位個数、デフォルト40
 * @param top_p サンプリングする確率値の範囲、デフォルト0.9（0.9〜1.0）
 * @param temp 温度パラメータ、デフォルト0.4
 * @param dist シード、デフォルト1234
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   LLMのサンプリングの設定を行います。設定はプロンプトの設定時（ailiaLLMSetPrompt、
 *   ailiaLLMSetMultimodalPrompt、ailiaLLMSetPromptJson）に取り込まれ、次のプロンプトから反映されます。
 *   設定済みのプロンプトの生成には影響しません。
 *
 * \~english
 * @brief Set the sampling parameter.
 * @param llm A pointer to the LLM instance pointer
 * @param top_k Sampling probability value's top number, default 40
 * @param top_p Sampling probability value range, default 0.9 (0.9 to 1.0)
 * @param temp Temperature parameter, default 0.4
 * @param dist Seed, default 1234 
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *  Set LLM sampling parameters. They are captured when a prompt is set
 *  (ailiaLLMSetPrompt, ailiaLLMSetMultimodalPrompt, ailiaLLMSetPromptJson) and
 *  apply from the next prompt; generation for the current prompt is unchanged.
 */
AILIA_LLM_API int ailiaLLMSetSamplingParams(struct AILIALLM* llm, unsigned int top_k, float top_p, float temp, unsigned int dist);

/**
 * \~japanese
 * @brief 反復ペナルティを設定します。
 * @param llm LLMオブジェクト
 * @param penalty 正の有限値。1.0（デフォルト）で無効、1より大きい値で反復を抑制します。
 * @param last_n 対象とする直近のトークン数（0以上、0で無効）
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   次のプロンプトから、入力と生成済みテキストの両方を対象にします。
 *
 * \~english
 * @brief Set the repetition penalty.
 * @param llm LLM instance
 * @param penalty Positive finite factor. Values above 1 discourage repetition. 1.0 (default) disables it.
 * @param last_n Nonnegative number of recent tokens to consider (0 disables the penalty)
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Starting with the next prompt, the penalty applies to both input and generated text.
 */
AILIA_LLM_API int ailiaLLMSetRepetitionPenalty(struct AILIALLM* llm, float penalty, int last_n);

/**
 * \~japanese
 * @brief Thinking（推論過程の出力）を有効または無効にします。
 * @param llm LLMオブジェクトポインタへのポインタ
 * @param enable 0で無効、0以外で有効（デフォルト：無効）
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   Thinkingモデル（Gemma4等）の推論過程の出力を制御します。ailiaLLMSetPromptの前に実行する必要があります。
 *
 * \~english
 * @brief Enable or disable thinking (reasoning output).
 * @param llm A pointer to the LLM instance pointer
 * @param enable 0 to disable, non-zero to enable (default: disabled)
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Controls whether thinking models (e.g. Gemma4) output their reasoning process.
 *   Must be called before ailiaLLMSetPrompt.
 */
AILIA_LLM_API int ailiaLLMSetThinking(struct AILIALLM* llm, unsigned int enable);

/**
 * \~japanese
 * @brief プロンプトを設定します。
 * @param llm LLMオブジェクトポインタへのポインタ
 * @param message メッセージの配列
 * @param message_cnt メッセージの数
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   LLMに問い合わせるプロンプトを設定します。
 *   ChatHistoryもmessageに含めてください。
 *   ツール設定中はINVALID_STATEを返します。最初のuserメッセージからailiaLLMSetPromptJsonを使用してください。
 *   ailiaLLMSetToolsでツールを解除すると本APIを再び使用できます。
 *   messageの内容は内部でコピーされるため、呼び出し後に開放することができます。
 *   エラーを返した場合、設定済みのプロンプトは破棄されます。次にプロンプトの設定が成功するまで、
 *   ailiaLLMGenerateとailiaLLMGetResponseJsonはINVALID_STATEを、トークン数の取得は0を返します。
 *
 * \~english
 * @brief Set the prompt.
 * @param llm A pointer to the LLM instance pointer
 * @param message Array of messages
 * @param message_cnt Number of messages
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Set the prompt to query the LLM.
 *   Please include ChatHistory in the message as well.
 *   Returns INVALID_STATE while tools are configured. Use ailiaLLMSetPromptJson from the first user message.
 *   Clear tools with ailiaLLMSetTools to use this API again.
 *   The contents of the message are copied internally, so you can free them after the call.
 *   On error, the previously set prompt is discarded: until a prompt is set successfully,
 *   ailiaLLMGenerate and ailiaLLMGetResponseJson return INVALID_STATE and the token counts are 0.
 */
AILIA_LLM_API int ailiaLLMSetPrompt(struct AILIALLM* llm, const AILIALLMChatMessage * message, unsigned int message_cnt);

/**
 * \~japanese
 * @brief 生成を行います。
 * @param llm LLMオブジェクトポインタ
 * @param done 生成が完了したか
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   デコードした結果はailiaLLMGetDeltaText APIで取得します。
 *   ailiaLLMGenerateを呼び出すたびに1トークンずつデコードします。
 *   doneは0か1を取ります。doneが1の場合、生成完了となります。
 *   doneが1になった後は、次にプロンプトを設定するまで、呼び出すたびにdone=1を返し、テキストは追加されません。
 *   コンテキストが一杯になると \ref AILIA_LLM_STATUS_CONTEXT_FULL を返します。
 *   プロンプトが設定されていない場合は \ref AILIA_LLM_STATUS_INVALID_STATE を返します。
 *
 * \~english
 * @brief Perform generate
 * @param llm A LLM instance pointer
 * @param done Generation complete?
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   The decoded result is obtained through the ailiaLLMGetDeltaText API.
 *   Each call to ailiaLLMGenerate decodes one token at a time.
 *   The value of done is 0 or 1. If done is 1, the generation is complete.
 *   After done becomes 1, every call returns done=1 with no new text until the next prompt is set.
 *   Returns \ref AILIA_LLM_STATUS_CONTEXT_FULL when the context is full, and
 *   \ref AILIA_LLM_STATUS_INVALID_STATE when no prompt is set.
 */
AILIA_LLM_API int ailiaLLMGenerate(struct AILIALLM* llm, unsigned int *done);

/**
 * \~japanese
 * @brief テキストの長さを取得します。(NULL文字含む)
 * @param llm       LLMオブジェクトポインタ
 * @param buf_size  テキストの長さ
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Gets the size of text. (Include null)
 * @param llm       A LLM instance pointer
 * @param buf_size  The length of text
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 */
AILIA_LLM_API int ailiaLLMGetDeltaTextSize(struct AILIALLM* llm, unsigned int *buf_size);

/**
 * \~japanese
 * @brief テキストを取得します。
 * @param llm       LLMオブジェクトポインタ
 * @param text      テキスト(UTF8)
 * @param buf_size  バッファサイズ
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   直前のailiaLLMGenerateで追加されたテキストを返します。プロンプトの設定直後、生成完了後、
 *   およびプロンプト未設定時は空文字列です。モデル未読込の場合は \ref AILIA_LLM_STATUS_INVALID_STATE が返ります。
 *
 * \~english
 * @brief Gets the decoded text.
 * @param llm       A LLM instance pointer
 * @param text      Text(UTF8)
 * @param buf_size  Buffer size
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Returns the text added by the last ailiaLLMGenerate call. It is empty right after a prompt is set,
 *   after generation completes and when no prompt is set. Returns \ref AILIA_LLM_STATUS_INVALID_STATE
 *   if no model is open.
 */
AILIA_LLM_API int ailiaLLMGetDeltaText(struct AILIALLM* llm, char * text, unsigned int buf_size);

/**
 * \~japanese
 * @brief トークンの数を取得します。
 * @param llm   LLMオブジェクトポインタ
 * @param cnt   トークンの数
 * @param text  テキスト(UTF8)
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 *
 * \~english
 * @brief Gets the count of token.
 * @param llm   A LLM instance pointer
 * @param cnt   The count of token
 * @param text  Text(UTF8)
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 */
AILIA_LLM_API int ailiaLLMGetTokenCount(struct AILIALLM* llm, unsigned int *cnt, const char* text);

/**
 * \~japanese
 * @brief プロンプトトークンの数を取得します。
 * @param llm   LLMオブジェクトポインタ
 * @param cnt   プロンプトトークンの数
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   設定済みのプロンプトがコンテキスト上で占めるトークン数を返します。ailiaLLMSetPrompt、
 *   ailiaLLMSetMultimodalPrompt、ailiaLLMSetPromptJsonのいずれで設定した場合も同じ定義で、
 *   画像・音声を含むプロンプトでは埋め込みのトークン数を含みます。バックエンド（CPU/GPU、QNN）にも依存しません。
 *   プロンプトが設定されていない場合は0を返します。
 *
 * \~english
 * @brief Gets the count of prompt token.
 * @param llm   A LLM instance pointer
 * @param cnt   The count of prompt token
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Returns the number of context tokens the current prompt occupies. The definition is the same for
 *   ailiaLLMSetPrompt, ailiaLLMSetMultimodalPrompt and ailiaLLMSetPromptJson: prompts with images or
 *   audio include their embedding tokens. It does not depend on the backend (CPU/GPU or QNN).
 *   Returns 0 when no prompt is set.
 */
AILIA_LLM_API int ailiaLLMGetPromptTokenCount(struct AILIALLM* llm, unsigned int *cnt);

/**
 * \~japanese
 * @brief 生成したトークンの数を取得します。
 * @param llm   LLMオブジェクトポインタ
 * @param cnt   生成したトークンの数
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   現在のプロンプトに対して生成したトークン数を返します。生成終了のトークンを含みます。
 *   プロンプトが設定されていない場合と、プロンプトの設定直後は0を返します。
 *
 * \~english
 * @brief Gets the count of generated token.
 * @param llm   A LLM instance pointer
 * @param cnt   The count of generated token
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Returns the number of tokens generated for the current prompt, including the end-of-generation
 *   token. Returns 0 when no prompt is set and right after a prompt is set.
 */
AILIA_LLM_API int ailiaLLMGetGeneratedTokenCount(struct AILIALLM* llm, unsigned int *cnt);

/**
 * \~japanese
 * @brief LLMオブジェクトを破棄します。
 * @param llm LLMオブジェクトポインタ
 * @remark
 *   QNNを使用する場合は、ailiaLLMCreateを呼び出したスレッドで呼び出してください。
 *   QNN使用時に解放だけをUIスレッドなどの別スレッドへ移すと、その後、別のスレッドでQNNを使用する際に
 *   QnnDevice_create failed: code 14001が発生することがあります。
 *
 * \~english
 * @brief It destroys the LLM instance.
 * @param llm A LLM instance pointer
 * @remark
 *   When using QNN, this function must be called on the same thread that called ailiaLLMCreate.
 *   When using QNN, moving only the release operation to another thread, such as the UI thread, may cause
 *   QnnDevice_create failed: code 14001 when QNN is subsequently used on a different thread.
 */
AILIA_LLM_API void ailiaLLMDestroy(struct AILIALLM* llm);

/****************************************************************
 * マルチモーダル LLM API
 **/

/**
 * \~japanese
 * @brief マルチモーダルプロジェクタファイルを読み込みます。
 * @param llm LLMオブジェクトポインタ
 * @param mmproj_path MMPROJ GGUF、QNN（.qnn）、または Neuron Adapter（.neuron）のプロジェクタファイルのパス
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   マルチモーダル機能を使用するには、先にailiaLLMOpenModelFileでテキストモデルを読み込み、
 *   その後でこの関数でマルチモーダルプロジェクタを読み込む必要があります。
 *   画像入力（VLM）には画像対応、音声入力（ALM）には音声対応のプロジェクタが必要です。
 *   .neuron のプロジェクタは対応する Neuron Adapter のテキストモデルと組み合わせて使用します。
 *
 * \~english
 * @brief Load multimodal projector file.
 * @param llm A LLM instance pointer
 * @param mmproj_path Path to a multimodal projector in MMPROJ GGUF, QNN (.qnn), or Neuron Adapter (.neuron) format
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   To use multimodal features, you must first load the text model with ailiaLLMOpenModelFile,
 *   then load the multimodal projector with this function. A .qnn projector
 *   includes its device-specific context and needs no separate GGUF. Image input
 *   (VLM) requires a vision-capable projector, while audio input (ALM) requires
 *   an audio-capable projector. Use a .neuron projector with its matching Neuron Adapter text model.
 */
AILIA_LLM_API int ailiaLLMOpenMultimodalProjectorFileA(struct AILIALLM* llm, const char *mmproj_path);
AILIA_LLM_API int ailiaLLMOpenMultimodalProjectorFileW(struct AILIALLM* llm, const wchar_t *mmproj_path);

/**
 * \~japanese
 * @brief マルチモーダル機能がサポートされているかを確認します。
 * @param llm LLMオブジェクトポインタ
 * @param vision_support 画像入力（VLM）をサポートしているか
 * @param audio_support 音声入力（ALM）をサポートしているか
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   ailiaLLMOpenMultimodalProjectorFileの後に呼び出し可能です。
 *
 * \~english
 * @brief Check if multimodal features are supported.
 * @param llm A LLM instance pointer
 * @param vision_support Whether image input (VLM) is supported
 * @param audio_support Whether audio input (ALM) is supported
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Can be called after ailiaLLMOpenMultimodalProjectorFile.
 */
AILIA_LLM_API int ailiaLLMGetMultimodalCapabilities(struct AILIALLM* llm, unsigned int *vision_support, unsigned int *audio_support);

/**
 * \~japanese
 * @brief マルチモーダルプロンプトを設定します。
 * @param llm LLMオブジェクトポインタ
 * @param message マルチモーダルメッセージの配列
 * @param message_cnt メッセージの数
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   マルチモーダル対応のプロンプトを設定します。メッセージのcontentに<__media__>プレースホルダーを含め、
 *   対応するメディアデータをmedia_dataに設定してください。
 *   例: "この画像について説明してください: <__media__>"
 *   messageの内容は内部でコピーされるため、呼び出し後に開放することができます。
 *   画像はファイルパス、エンコード済みバッファ（JPG、PNG等）、またはRaw RGBデータから読み込み可能です。
 *   音声はWAV/MP3/FLACのファイルパスまたはエンコード済みバッファから読み込み可能です。
 *   KVキャッシュの再利用では、ファイル入力とバッファ入力は内容のハッシュで同一性を判定します。
 *   エンコーダー出力は現在のプロンプトに含まれるメディアの分だけ保持し、履歴から外れた分は解放します。
 *   デコード済みの画像・音声は設定処理の終了時に解放します。
 *   メディアを含まないプロンプトへの切り替えが成功すると、メディアのキャッシュを解放します。
 *   エラーを返した場合はailiaLLMSetPromptと同様に、設定済みのプロンプトを破棄します。
 *
 * \~english
 * @brief Set multimodal prompt.
 * @param llm A LLM instance pointer
 * @param message Array of multimodal messages
 * @param message_cnt Number of messages
 * @return
 *   If this function is successful, it returns  \ref AILIA_LLM_STATUS_SUCCESS , or an error code otherwise.
 * @details
 *   Set multimodal prompt. Include <__media__> placeholders in message content,
 *   and set corresponding media data in media_data.
 *   Example: "Describe this image: <__media__>"
 *   The content of message is copied internally, so it can be freed after the call.
 *   Images can be loaded from file path, encoded buffer (JPG, PNG, etc.), or raw RGB data.
 *   Audio accepts WAV/MP3/FLAC file paths or encoded buffers, with width/height=0.
 *   KV cache reuse identifies file and buffer media by their content hashes.
 *   Encoder outputs are retained only for media in the current prompt; removed media is evicted.
 *   Decoded images/audio are released when prompt setup returns.
 *   Successfully switching to a prompt without media releases the media caches.
 *   On error, the previously set prompt is discarded as with ailiaLLMSetPrompt.
 * @note With tools configured, returns INVALID_STATE. Use ailiaLLMSetPromptJson for tool use with media.
 */
AILIA_LLM_API int ailiaLLMSetMultimodalPrompt(struct AILIALLM* llm, const AILIALLMMultimodalChatMessage * message, unsigned int message_cnt);

/****************************************************************
 * TOOL USE API
 **/

/**
 * \~japanese
 * @brief OpenAI互換のツール定義JSON配列を設定します。NULL/空文字列/空配列で解除します。
 * @param llm LLMオブジェクト
 * @param tools_json UTF-8のツール定義
 * @details tools設定中はSetPrompt/SetMultimodalPromptがINVALID_STATEを返します。
 *   最初のuser入力からSetPromptJsonを使用し、Generateで生成後、GetResponseJsonでassistant JSONを取得します。
 *   deltaはプレビュー用です。アプリ側で連結する必要はありません。結果はtool_call_idで返します。
 *   設定変更後は新しいプロンプトを設定してください。不正な定義はINVALID_ARGUMENTです。
 * \~english
 * @brief Sets OpenAI-compatible tool definitions. NULL, empty string or array clears tools.
 * @param llm LLM instance
 * @param tools_json UTF-8 tool definition array
 * @details SetPrompt/SetMultimodalPrompt return INVALID_STATE while tools are configured.
 *   Use SetPromptJson from the first user input, generate, then retrieve assistant JSON with GetResponseJson.
 *   Deltas are optional previews; no concatenation is required. Return results using tool_call_id.
 *   Set a new prompt after changing tools. Invalid definitions return INVALID_ARGUMENT.
 */
AILIA_LLM_API int ailiaLLMSetTools(struct AILIALLM* llm, const char *tools_json);

/**
 * \~japanese
 * @brief 構造化されたJSON会話履歴からプロンプトを設定します。
 * @param llm LLMオブジェクトポインタ
 * @param messages_json UTF-8の空でないメッセージJSON配列（NULL終端）
 * @details
 *   roleはsystem/user/assistant/tool、contentは文字列またはnullです。userはcontent配列にも対応します。
 *   配列要素は{"type":"text","text":"..."}、またはtypeがimage/audioでfile_path（ローカルファイル）か
 *   data（標準Base64のエンコード済みファイル）を1つ指定します。
 *   画像はJPEG/PNG等、音声はWAV/MP3/FLACに対応します。
 *   メディアは対応projectorの読込が必要です。URL取得・生PCM/RGB・動画には対応しません。
 *   配列順に入力します。メディア入力の内容・順序・個数と履歴の接頭部が一致し、
 *   必要なKV位置が残っている場合はKVキャッシュを再利用します。
 *   エンコード結果はバックエンドのキャッシュ条件に従って再利用します。
 *   GGUF・QNNともにKVの再構築が必要な場合も、保持中のメディアのエンコーダー出力を再利用できます。
 *   ファイルの内容ハッシュは毎回確認し、メディアの内容が変更された場合は再評価します。
 *   エンコーダー出力は現在のプロンプトに含まれるメディアの分だけ保持し、履歴から外れた分は解放します。
 *   デコード済みの画像・音声は設定処理の終了時に解放します。
 *   メディアを含まないプロンプトへの切り替えが成功すると、メディアのキャッシュを解放します。
 *   assistantのcontentをモデル固有構文として再解析しません。reasoning_contentとtool_callsを明示してください。
 *   ailiaLLMGetResponseJsonの結果をassistantメッセージとしてそのまま追加できます。
 *   tool_callsはtype="function"、空でないidとfunction.name、JSONオブジェクトを表す文字列function.argumentsを必要とします。
 *   idはassistant内で一意とし、後続ターンでは再利用できます。
 *   tool結果のcontentは文字列、tool_call_idは直前のassistantの呼び出しIDです。
 *   連続するtool結果は順序ではなくIDで対応付け、ツール名を補います。重複・不一致の結果は拒否します。
 *   不完全なargumentsは補完・破棄せずエラーとします。GetResponseJsonがPARSE_ERRORの場合は、
 *   失敗したassistantを追加せず、既存履歴に再試行を指示するuserメッセージを追加してください。
 *   SetTools(NULL)後も過去のtool_callsとtool結果を入力できます。結果JSONはツール解除前に取得してください。
 *   入力は呼び出し後に解放できます。成功後はailiaLLMGenerateで生成します。
 * @return 成功時SUCCESS。不正なJSON・型・ID対応・引数はINVALID_ARGUMENT。
 *   モデル未読込の場合はINVALID_STATE。
 *   その他の生成準備エラーはailiaLLMSetPromptと同じです。
 *   エラーを返した場合はailiaLLMSetPromptと同様に、設定済みのプロンプトを破棄します。
 * \~english
 * @brief Sets a prompt from structured JSON conversation history.
 * @param llm A LLM instance pointer
 * @param messages_json Nonempty UTF-8 JSON message array (null terminated)
 * @details
 *   Roles are system/user/assistant/tool; content is a string or null. User content also accepts arrays.
 *   Parts are {"type":"text","text":"..."}, or type image/audio with exactly one of file_path (local file)
 *   and data (standard padded Base64 encoded file). JPEG/PNG and WAV/MP3/FLAC are supported by the decoder.
 *   Media requires a compatible loaded projector. URLs, raw PCM/RGB and video are unsupported.
 *   Parts retain input order. Matching history prefixes reuse KV when ordered media inputs are unchanged
 *   and the required KV positions remain resident. Encoded media is reused subject to backend cache conditions.
 *   GGUF and QNN reuse retained encoder outputs even when KV must be rebuilt.
 *   File content hashes are checked on each call; changed media content is re-evaluated.
 *   Encoder outputs are retained only for media in the current prompt; removed media is evicted.
 *   Decoded images/audio are released when prompt setup returns.
 *   Successfully switching to a prompt without media releases the media caches.
 *   Assistant content is not reparsed as model-specific syntax. Supply reasoning_content and tool_calls explicitly.
 *   Append the assistant JSON returned by ailiaLLMGetResponseJson directly to the array.
 *   Each tool call requires type="function", nonempty id and function.name, and function.arguments as a JSON-object string.
 *   IDs must be unique within an assistant message but may be reused in later turns.
 *   Tool results require string content and tool_call_id matching the preceding assistant.
 *   Consecutive results are matched by ID, not position; names are filled in. Duplicate/unmatched results are rejected.
 *   Incomplete arguments are rejected, never repaired or discarded. If GetResponseJson returns PARSE_ERROR,
 *   do not append the failed assistant; append a retry user message to the existing history.
 *   Historical tool calls/results remain accepted after SetTools(NULL). Retrieve response JSON before clearing tools.
 *   Input can be freed after the call. On success, generate with ailiaLLMGenerate.
 * @return SUCCESS on success; INVALID_ARGUMENT for invalid JSON, types, ID associations or arguments;
 *   INVALID_STATE if no model is loaded.
 *   Other prompt preparation errors are the same as ailiaLLMSetPrompt.
 *   On error, the previously set prompt is discarded as with ailiaLLMSetPrompt.
 */
AILIA_LLM_API int ailiaLLMSetPromptJson(struct AILIALLM* llm, const char *messages_json);

/**
 * \~japanese
 * @brief SDK内部に蓄積した生成結果のassistant JSONサイズを取得します（NULL文字含む）。
 * @param llm LLMオブジェクト
 * @param buf_size 必要なバッファサイズ
 * @details ailiaLLMGetResponseJsonと同じ解析条件・エラーを適用します。
 * \~english
 * @brief Gets the buffered assistant JSON size, including the terminating null.
 * @param llm LLM instance
 * @param buf_size Required buffer size
 * @details Same parsing rules and errors as ailiaLLMGetResponseJson.
 */
AILIA_LLM_API int ailiaLLMGetResponseJsonSize(struct AILIALLM* llm, unsigned int *buf_size);

/**
 * \~japanese
 * @brief SDK内部に蓄積した生成結果を構造化assistant JSONとして取得します。
 * @param llm LLMオブジェクト
 * @param json UTF-8出力バッファ
 * @param buf_size バッファサイズ
 * @details Generateで生成した出力をSDKが連結します。GetDeltaTextの取得・連結は不要です。
 *   成功したJSONをSetPromptJsonの履歴配列に追加できます。新しいプロンプトで蓄積をリセットします。
 *   生成完了後に呼び出してください。未完了の呼び出し/ThinkingはPARSE_ERRORで、補完しません。
 *   プロンプト未設定やtools/Thinking変更後はINVALID_STATE。生成前は空のassistantを返します。
 *   NULL引数や不足したバッファはINVALID_ARGUMENTです。取得しても蓄積は消えません。
 * \~english
 * @brief Gets structured assistant JSON from output accumulated inside the SDK.
 * @param llm LLM instance
 * @param json UTF-8 output buffer
 * @param buf_size Buffer size
 * @details No GetDeltaText calls or application-side concatenation are required.
 *   Append the returned object to SetPromptJson history. A new prompt resets accumulated output.
 *   Call after generation completes. Unfinished calls/thinking return PARSE_ERROR without repair.
 *   An unset prompt or changed tools/thinking returns INVALID_STATE. Before generation, returns an empty assistant.
 *   Null arguments or insufficient buffers return INVALID_ARGUMENT. Reading does not consume the output.
 */
AILIA_LLM_API int ailiaLLMGetResponseJson(struct AILIALLM* llm, char *json, unsigned int buf_size);

/**
 * \~japanese
 * @brief 直近のエラー詳細を返します。
 * @return オブジェクト所有のUTF-8文字列。成功後は空文字列です。
 * @remark 次にエラー詳細を更新するAPIを呼び出すか、Destroyするまで有効です。
 * QNNのエラーでは元の数値コード、失敗したAPI、取得可能な対象名を含みます。
 * 同じオブジェクトへの並列API呼び出しはサポートしません。
 * \~english
 * @brief Returns details of the last error.
 * @return Object-owned UTF-8 string, empty after a successful operation.
 * @remark Valid until the next call that updates the error details or until Destroy.
 * QNN failures include the original code, failing API and object name when available.
 * Concurrent calls on the same object are not supported. A null handle returns
 * a static diagnostic string. This getter does not load the QNN plug-in.
 */
AILIA_LLM_API const char * ailiaLLMGetErrorDetail(struct AILIALLM * llm);

/**
 * \~japanese
 * @brief 現在の端末の SoC に対応する NPU モデル識別名を取得します。
 * @param model_name 識別名の格納先（例: "sm8475"、"mt6991"、"mt8391"、"imx95"）。
 *   文字列はライブラリが所有します。呼び出し元で解放しないでください。
 * @return 成功時は \ref AILIA_LLM_STATUS_SUCCESS を返します。NPU 検出が利用できない場合は
 *   \ref AILIA_LLM_STATUS_UNIMPLEMENTED を、QNN で SoC を識別できない場合は
 *   \ref AILIA_LLM_STATUS_OTHER_ERROR を返します。
 * @details Qualcomm QNN、MediaTek Neuron Adapter、NXP Neutron に対応します。モデルの読み込み前に呼び出せます。
 *   MediaTek の SoC ID を取得できれば、その識別名を返します。Android 11 以前などで取得できない場合は
 *   QNN 対応ビルドであれば QNN の検出を試みます。
 *   識別名の取得はモデルの配布状況や実行可否を保証しません。
 *   この関数は \ref ailiaLLMGetErrorDetail の内容を更新しません。
 *
 * \~english
 * @brief Gets the NPU model identifier for the current device's SoC.
 * @param model_name Storage for the identifier (e.g. "sm8475", "mt6991", "mt8391", or "imx95").
 *   The library owns the returned string.
 * @return \ref AILIA_LLM_STATUS_SUCCESS, \ref AILIA_LLM_STATUS_UNIMPLEMENTED when
 *   NPU detection is unavailable, or \ref AILIA_LLM_STATUS_OTHER_ERROR for
 *   QNN detection failures or SoCs unrecognized by QNN.
 * @details Supports Qualcomm QNN, MediaTek Neuron Adapter and NXP Neutron. Call without opening a model.
 *   Returns the MediaTek SoC identifier when available. If unavailable, for example on Android 11
 *   or earlier, the library attempts QNN detection when built with QNN support.
 *   An identifier does not guarantee that a model is available or can run on the device.
 *   This function does not update \ref ailiaLLMGetErrorDetail.
 */
AILIA_LLM_API int ailiaLLMGetModelName(const char **model_name);
    
/* QNN API */

/**
 * \~japanese
 * @brief QNNの省メモリGraphSwitchingを設定します。
 * @param llm LLMオブジェクト
 * @param enabled 0: 無効（既定値）、1: 有効
 * @return 成功時はAILIA_LLM_STATUS_SUCCESS。モデルを開いた後はINVALID_STATE。
 * @details ailiaLLMCreate後、モデルを開く前に呼び出してください。
 * LLM、MTP、画像・音声グラフに適用します。
 * 無効時（既定値）はコンテキストを保持して速度を優先します。MTPを使用する場合はMTPを開く時点でLLM・MTPのコンテキストを、使用しない場合は最初の生成時または画像・音声の読み込み前にLLMのコンテキストを読み込みます。
 * 有効時はコンテキストを必要時に読み込み、画像・音声とLLMの切り替え時に解放することでメモリ使用量を削減しますが、再ロードにより処理時間が増える場合があります。
 * 画像・音声のコンテキストは、どちらの場合も初回使用時に読み込みます。
 * メモリに余裕がない端末（SM8475のVLMなど）では有効にしてください。
 * QNNが使用できない環境で有効化を指定した場合はAILIA_LLM_STATUS_UNIMPLEMENTEDを返します。
 * 無効化はQNN非対応環境でも成功します。
 * \~english
 * @brief Configures QNN low-memory graph switching.
 * @param llm LLM instance
 * @param enabled 0: disabled (default), 1: enabled
 * @return SUCCESS, INVALID_ARGUMENT, INVALID_STATE after model open, or
 * AILIA_LLM_STATUS_UNIMPLEMENTED when enabling without QNN.
 * @details Call after Create and before opening a model. Applies to LLM, MTP, vision and audio graphs.
 * When disabled (default), contexts are retained to prioritize speed. The LLM context is
 * loaded with the MTP context when the MTP model is opened, or otherwise on the first
 * generation or before the first vision or audio input. When enabled, contexts are loaded when
 * needed and released when switching between media and the LLM to reduce memory usage,
 * but reloading may increase processing time. In both modes, vision and audio contexts
 * are loaded on first use. Enable this on devices with limited memory (e.g. VLM on SM8475).
 * Disabling succeeds even when QNN is unavailable.
 */
AILIA_LLM_API int ailiaLLMSetQNNGraphSwitching(struct AILIALLM* llm, unsigned int enabled);


/**
 * \~japanese
 * @brief 現在の端末に対応するQNNモデル名を取得します。
 * @param model_name QNNモデル名の格納先（例: "sm8475"）。返された文字列は
 *   libraryが所有するため、呼び出し側で解放しないでください。
 * @return
 *   成功した場合は \ref AILIA_LLM_STATUS_SUCCESS 、そうでなければエラーコードを返す。
 * @details
 *   返される名前はailia_llm_compile_cが生成するtext modelのファイル名から
 *   `.qnn`を除いた部分と一致します。画像入力（VLM）／音声入力（ALM）用projectorは
 *   同じ名前に`-mmproj.qnn`を付けたファイルです。QNNはAndroid arm64と
 *   Windows ARM64に対応します。この呼び出しでQNN plug-inを初めて
 *   遅延loadします。未対応SoCでは \ref AILIA_LLM_STATUS_OTHER_ERROR 、plug-inが
 *   存在しない場合、およびBUILD_QNN以外では
 *   \ref AILIA_LLM_STATUS_UNIMPLEMENTED を返します。
 *
 * \~english
 * @brief Gets the QNN model name for the current device.
 * @param model_name Storage for the QNN model name (for example, "sm8475").
 *   The library owns the returned string; the caller must not free it.
 * @return
 *   If this function is successful, it returns \ref AILIA_LLM_STATUS_SUCCESS,
 *   or an error code otherwise.
 * @details
 *   The returned name matches the text model filename emitted by
 *   ailia_llm_compile_c, excluding `.qnn`. The image-input (VLM) / audio-input
 *   (ALM) projector uses the same name followed by `-mmproj.qnn`. QNN is
 *   supported on Android arm64 and Windows ARM64. This call lazily loads the QNN plug-in.
 *   An unsupported SoC returns \ref AILIA_LLM_STATUS_OTHER_ERROR. A missing
 *   plug-in or a non-BUILD_QNN library returns
 *   \ref AILIA_LLM_STATUS_UNIMPLEMENTED.
 */
AILIA_LLM_API int ailiaLLMGetQNNModelName(const char** model_name);

#ifdef __cplusplus
}
#endif

#endif // INCLUDED_AILIA_LLM
