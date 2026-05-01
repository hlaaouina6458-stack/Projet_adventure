#pragma once
//  GameException.h  –  Hiérarchie d'exceptions du jeu
//  Gestion des exceptions (try/catch/throw)
//  Héritage  (GameException ← sous-classes)

#include <stdexcept>
#include <string>

namespace GameExceptions {

    // ── Classe de base (classe mère abstraite) ────────────────
    // Hérite de std::runtime_error (héritage public)
    class GameException : public std::runtime_error {
    public:
        explicit GameException(const std::string& msg)
            : std::runtime_error(msg) {}

        // Méthode virtuelle pure → classe abstraite (cours POO)
        virtual const char* category() const noexcept = 0;

        virtual ~GameException() = default;
    };

    // ── Sous-classe : erreur de chargement de ressource ──────
    class ResourceLoadException : public GameException {
    public:
        explicit ResourceLoadException(const std::string& filename)
            : GameException("Impossible de charger : " + filename)
            , m_filename(filename) {
        }

        const char* category() const noexcept override {
            return "ResourceLoad";
        }
        const std::string& filename() const { return m_filename; }

    private:
        std::string m_filename;
    };

    // ── Sous-classe : erreur de niveau invalide ───────────────
    class InvalidLevelException : public GameException {
    public:
        explicit InvalidLevelException(int lvl)
            : GameException("Niveau invalide : " + std::to_string(lvl))
            , m_level(lvl) {
        }

        const char* category() const noexcept override {
            return "InvalidLevel";
        }
        int level() const { return m_level; }

    private:
        int m_level;
    };

    // ── Sous-classe : erreur d'état de jeu ───────────────────
    class InvalidStateException : public GameException {
    public:
        explicit InvalidStateException(const std::string& detail)
            : GameException("Etat invalide : " + detail) {
        }

        const char* category() const noexcept override {
            return "InvalidState";
        }
    };

} // namespace GameExceptions