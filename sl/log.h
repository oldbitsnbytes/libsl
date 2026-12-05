////////////////////////////////////////////////////////////////////////////////////////////
//   Copyright (C) ...,2025,... by Serge Lussier
//   serge.lussier@oldbitsnbytes.club / lussier.serge@gmail.com
//   ----------------------------------------------------------------------------------
//   Unless otherwise specified, all Codes and files in this project is written
//   by the author and owned by the author (Serge Lussier), unless otherwise specified.
//   ----------------------------------------------------------------------------------
//   Copyrights from authors other than Serge Lussier also apply here.
//   Open source FREE licences also apply to the code from the author (Serge Lussier)
//   ----------------------------------------------------------------------------------
//   Usual GNU FREE GPL-1,2, MIT... or whatever -  apply to this project.
//   ----------------------------------------------------------------------------------
//   NOTE : All source code that I am the only author, I reserve for myself, the rights to
//   make it to restricted private license.
////////////////////////////////////////////////////////////////////////////////////////////



#pragma once
#include <sl/rem.h>
#include <sl/string.h>

#include <source_location>
#include <fstream>
#include <sl/object.h>

class log {
    static log* book;
public:

    enum ctrl : Integers::u8
    {
        end     = 0,
        eol     = 1,
        push    = 2,
        time    = 3,
    };

    log(std::string book_filename);
    ~log();


    /*!
     *   log entry:
     *   :START -> [channel <> Output ? HEADER : Indentation -> INPUTS]
     *   HEADER -> hh-mm-ss-mmm [channel] {?file,?line,(?function -> EOL)};
     *   :INPUTS
     *   :CONTROL-CODE: | Format | EOL | END INPUTS
     *   :Flush -> START
     */
    struct entry{

        enum class state : Integers::u8
        {
            head,
            inputs,
            commit
        }line_state{state::head};

        static std::mutex ent_mtx;

        rem::code code{};
        rem::channel type{};
        rem::code stage();
        sl::string text{};
        entry() = default;
        entry(rem::channel type_);
        entry(const log::entry& e)=default;
        entry(log::entry&&) noexcept = default;
        entry& operator=(const log::entry& e){ code = e.code; type = e.type; return *this;};
        entry& operator=(log::entry&&) noexcept = default;
        ~entry();
        void reset();
        entry& operator<<(std::string str_);
        entry& operator<<(sl::string str_);
        entry& operator<<(const char* str_);
        entry& operator<<(rem::channel type_);
        entry& operator<<(rem::code code_);
        //ent& operator<<(std::source_location&& loc);
        //ent& operator<<(rem::Fn Fn_);
        entry& operator<<(rem::Action A_);
        entry& operator<<(ctrl ctrl_);
        entry& operator<<(color::value col);
        entry& operator<<(color::pair colors);
        entry& operator<<(double v) { stage(); text << v; return *this; }
        template<typename T> entry& operator << (const T& v) { stage(); text << v; return *this; }
    };

#pragma region book_channels
    // book 'channels' - outputs book::ent instances
    // Grâce á la recherche google ( possiblement l'IA ) à-propos de std::endl, je me suis rendu compte que  je pouvais
    // faire semblabe ici aussi et que ça économise grandement en cpu en pré-instantiant les channels d'entrés globales statiques au lieu de
    // re-créer systématiquement des book::ent en fou á chaque invocation!
    static log::entry error      ;
    static log::entry status     ;
    static log::entry warning    ;
    static log::entry fatal      ;
    static log::entry except     ;
    static log::entry message    ;
    static log::entry write      ;
    static log::entry debug      ;
    static log::entry info       ;
    static log::entry comment    ;
    static log::entry syntax     ;
    static log::entry test       ;
    static log::entry interrupted;
    static log::entry aborted    ;
    static log::entry segfault   ;
    // -------------------------------------------------
#pragma endregion log_channels


    /*!
 * @note Je ne suis pas encore fix&eacute; sur le nom de cette structure de donn&eacutel;es d&ucirc; &aagrave; son r&ocirc;le.
 *       Not fixed on the name of this data structure due to its role.
 */

    struct scope {
        // ... vos membres (parent, title, etc.) ...
        friend class log;
        scope* _parent{nullptr};
        u8 _indentation_width{2};
        u8 _depth{0};  ///< 0 = root; beginning. -> indentation = depth * indentation_width;
        std::string _title{};
        //std::vector<log::entry> _entries{};
        bool dead = false;

        scope(scope* parent_bloc_, std::string_view title_);
        // 1. Constructeur de mouvement (Move Constructor)
        // Il est appelé lors de : auto _ = log::enter();
        scope(scope&& other) noexcept {
            // On copie les données manuellement ou via une fonction privée
            // pour éviter d'appeler l'opérateur d'affectation de mouvement
            // qui pourrait causer des problèmes de logique ou de récursion.
            _parent = other._parent;
            _title = other._title;
            _depth = other._depth;
            _indentation_width = other._indentation_width;

            // IMPORTANT : On met à jour le pointeur global vers 'this' (la nouvelle adresse)
            log::_current_scope = this;
        }

        // 2. Opérateur d'affectation de mouvement (Move Assignment)
        // On le définit pour être complet, mais on l'utilise avec précaution.
        scope& operator=(scope&& other) noexcept {
            if (this != &other) {
                // On copie les données
                _parent = other._parent;
                _title = other._title;
                // ...

                // Note : On ne touche pas à log::_current_scope ici
                // car si 'this' était déjà le scope actuel, son adresse n'a pas changé.
            }
            return *this;
        }
        rem::code  indent(std::string& txt);
        std::string const& title() const;
        [[nodiscard]] std::string debug_details() const;
        // 3. Le Destructeur (Le point critique)
        ~scope() {
            // CRUCIAL : On ne doit mettre à jour le pointeur global
            // QUE si cet objet est bien le scope actuel.
            if (log::_current_scope == this) {
                if (_parent) {
                    log::_current_scope = _parent;
                } else {
                    log::_current_scope = &log::_root_scope;
                }
            }
        }

        // Interdire la copie pour garantir la sécurité du pointeur global
        scope(const scope&) = delete;
        scope& operator=(const scope&) = delete;
    };

    struct file {
        std::ostream*   file_ptr{nullptr}; ///< Ununsed yet, for future 'under-screen' console output alternative...
        // Inutilisé, pour les futures sorties alternatives en sous-écrans
        file(std::string book_filename, std::ios_base::openmode mode_=std::ios_base::trunc|std::ios_base::out);
        ~file();

        std::ios_base::openmode mode{std::ios_base::app|std::ios_base::out};
        std::ofstream   out{};
        std::string     filename;
        bool            is_open{false};
        std::vector<std::string> cached_lines{};
        rem::code       open();
        rem::code       close();
        rem::code       push(std::string str);
        rem::code       flush();

        size_t     seuil{4096};
        bool       stop{false};
        std::recursive_mutex mtx;
        std::jthread worker;
        void       run(const std::stop_token &stoken);
        void       stop_worker();

    } static *out_file;

    class exception :  public std::exception
    {
    public:

        explicit exception():std::exception() { _e_ = true; }
        explicit exception(const char *txt) { _msg_ = txt; _e_ = false; }
        explicit exception(const std::string &txt) { _msg_ = txt; _e_ = false; }

        ~exception() noexcept override {
            _msg_.clear();
        }

        const char* what() const noexcept override;

        log::exception operator[](const log::entry& el);
    private:
        bool _e_;
        mutable std::string _msg_;
        log::entry _log_;
    };
    rem::code stop();
    rem::code open(std::ios_base::openmode a_mode);
    rem::code close();


    static log::scope  enter(std::source_location&& loc = std::source_location::current());

    static log::scope* current_scope();

private:
    friend class log::scope;

    static log::scope* _current_scope;

    static log::scope _root_scope;
};


