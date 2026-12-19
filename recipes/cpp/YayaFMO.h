// Included at the READFMO definition in the disposable POSIX YAYA build tree.
extern "C" char *utatane_yaya_read_fmo();
CValue CSystemFunction::READFMO(CSF_FUNCPARAM &p)
{
    if (p.arg.array_size() > 0) {
        const auto name = p.arg.array()[0].GetValueString();
        if (!name.empty() && name != L"Sakura" && name != L"SakuraUnicode") {
            SetError(13);
            return CValue(F_TAG_NOP, 0);
        }
    }
    if (p.arg.array_size() > 1 && GetCharset(p.arg.array()[1], L"READFMO", p.dicname, p.line) < 0)
        return CValue(F_TAG_NOP, 0);
    // The host sends UTF-8 for both names. The VM receives Unicode text.
    char *data = utatane_yaya_read_fmo();
    auto *text = data ? Ccct::MbcsToUcs2(data, CHARSET_UTF8) : nullptr;
    free(data);
    if (!text) {
        SetError(13);
        return CValue(F_TAG_NOP, 0);
    }
    CValue result(text);
    free(text);
    return result;
}
