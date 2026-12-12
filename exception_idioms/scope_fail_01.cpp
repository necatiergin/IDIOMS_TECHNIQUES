// usage model

void update_database(Database& db)
{
    db.begin_transaction();

    try {
        db.insert_record();
        db.update_record();
        db.delete_record();

        db.commit();
    }
    catch (...) {
        db.rollback();
        throw;
    }
}

// alternative for above

void update_database(Database& db)
{
    db.begin_transaction();

    auto guard = scope_fail([&db]() noexcept {
        db.rollback();
    });

    db.insert_record();
    db.update_record();
    db.delete_record();

    db.commit();
}
